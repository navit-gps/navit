/*
 * Navit, a modular navigation system.
 * Copyright (C) 2005-2008 Navit Team
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * version 2 as published by the Free Software Foundation.
 */

package org.navitproject.navit;

import android.Manifest;
import android.content.Intent;
import android.content.pm.ApplicationInfo;
import android.content.pm.PackageManager;
import android.os.Handler;
import android.os.Looper;
import android.util.Log;

import androidx.car.app.AppManager;
import androidx.car.app.CarAppService;
import androidx.car.app.CarContext;
import androidx.car.app.Screen;
import androidx.car.app.Session;
import androidx.car.app.SurfaceCallback;
import androidx.car.app.SurfaceContainer;
import androidx.car.app.model.Action;
import androidx.car.app.model.ActionStrip;
import androidx.car.app.navigation.NavigationManager;
import androidx.car.app.navigation.model.MessageInfo;
import androidx.car.app.navigation.model.NavigationTemplate;
import androidx.car.app.validation.HostValidator;
import androidx.core.content.ContextCompat;
import androidx.lifecycle.Lifecycle;
import androidx.lifecycle.LifecycleEventObserver;

import java.util.Collections;
import java.util.List;

public final class NavitCarAppService extends CarAppService implements NavitHost {
    private static final String TAG = "NavitCarAppService";
    private static volatile boolean sCarSessionActive;
    private static volatile NavitCarAppService sInstance;
    private static volatile NavitCarScreen sActiveScreen;
    private static final Handler MAIN_HANDLER = new Handler(Looper.getMainLooper());

    @Override
    public void onCreate() {
        super.onCreate();
        sInstance = this;
    }

    @Override
    public void onDestroy() {
        NavitGraphics.detachCarSurface(null);
        sActiveScreen = null;
        sCarSessionActive = false;
        if (sInstance == this) {
            sInstance = null;
        }
        super.onDestroy();
    }

    static boolean isCarSessionActive() {
        return sCarSessionActive;
    }

    static NavitCarAppService getInstance() {
        return sInstance;
    }

    static void updateNavigationMessage(String message) {
        MAIN_HANDLER.post(() -> {
            NavitCarScreen screen = sActiveScreen;
            if (screen != null) {
                screen.setNavigationMessage(message);
            }
        });
    }

    native void startNativeEngine(String language, String dataDirectory, String mapDirectory);

    @Override
    public HostValidator createHostValidator() {
        if ((getApplicationInfo().flags & ApplicationInfo.FLAG_DEBUGGABLE) != 0) {
            return HostValidator.ALLOW_ALL_HOSTS_VALIDATOR;
        }
        return new HostValidator.Builder(getApplicationContext())
                .addAllowedHosts(androidx.car.app.R.array.hosts_allowlist_sample)
                .build();
    }

    @Override
    public Session onCreateSession() {
        return new NavitCarSession();
    }

    @Override
    public void fullscreen(int fullscreen) {
    }

    @Override
    public void disableSuspend() {
    }

    @Override
    public void runOptionsItem(int id) {
        if (id == 1) {
            NavitCallbackHandler.sendCommand(NavitCallbackHandler.CmdType.CMD_ZOOM_IN);
        } else if (id == 2) {
            NavitCallbackHandler.sendCommand(NavitCallbackHandler.CmdType.CMD_ZOOM_OUT);
        } else if (id == 99) {
            NavitCallbackHandler.sendCommand(NavitCallbackHandler.CmdType.CMD_CANCEL_ROUTE);
        } else {
            Log.w(TAG, "Ignoring phone-only menu action in car mode: " + id);
        }
    }

    @Override
    public void showMenu() {
    }

    @Override
    public int showNativeKeyboard() {
        return 0;
    }

    @Override
    public void hideNativeKeyboard() {
    }

    @Override
    public void exitNavit() {
        NavitCallbackHandler.sendCommand(NavitCallbackHandler.CmdType.CMD_CANCEL_ROUTE);
    }

    private final class NavitCarSession extends Session {
        private NavitCarScreen mScreen;

        NavitCarSession() {
            getLifecycle().addObserver((LifecycleEventObserver) (source, event) -> {
                if (event == Lifecycle.Event.ON_DESTROY) {
                    if (mScreen != null) {
                        mScreen.stopNavigation();
                    }
                    NavitGraphics.detachCarSurface(null);
                    sCarSessionActive = false;
                }
            });
        }

        @Override
        public Screen onCreateScreen(Intent intent) {
            sCarSessionActive = true;
            mScreen = new NavitCarScreen(getCarContext());
            mScreen.start(intent, NavitCarAppService.this);
            return mScreen;
        }

        @Override
        public void onNewIntent(Intent intent) {
            if (mScreen != null) {
                mScreen.handleIntent(intent);
            }
        }
    }

    private static final class NavitCarScreen extends Screen {
        private final NavigationManager mNavigationManager;
        private Intent mPendingIntent;
        private String mDestination;
        private boolean mNavigating;

        private final SurfaceCallback mSurfaceCallback = new SurfaceCallback() {
            @Override
            public void onSurfaceAvailable(SurfaceContainer surfaceContainer) {
                NavitGraphics.attachCarSurface(surfaceContainer.getSurface(),
                        surfaceContainer.getWidth(), surfaceContainer.getHeight());
            }

            @Override
            public void onSurfaceDestroyed(SurfaceContainer surfaceContainer) {
                NavitGraphics.detachCarSurface(surfaceContainer.getSurface());
            }
        };

        NavitCarScreen(CarContext carContext) {
            super(carContext);
            mNavigationManager = carContext.getCarService(NavigationManager.class);
            getLifecycle().addObserver((LifecycleEventObserver) (source, event) -> {
                if (event == Lifecycle.Event.ON_START) {
                    sActiveScreen = this;
                    carContext.getCarService(AppManager.class).setSurfaceCallback(mSurfaceCallback);
                } else if (event == Lifecycle.Event.ON_STOP) {
                    carContext.getCarService(AppManager.class).setSurfaceCallback(null);
                    NavitGraphics.detachCarSurface(null);
                    if (sActiveScreen == this) {
                        sActiveScreen = null;
                    }
                } else if (event == Lifecycle.Event.ON_DESTROY) {
                    NavitGraphics.detachCarSurface(null);
                    if (sActiveScreen == this) {
                        sActiveScreen = null;
                    }
                }
            });
        }

        void start(Intent intent, NavitCarAppService service) {
            mPendingIntent = intent;
            if (ContextCompat.checkSelfPermission(getCarContext(), Manifest.permission.ACCESS_FINE_LOCATION)
                    == PackageManager.PERMISSION_GRANTED) {
                initializeEngine(service, Collections.emptyList());
                return;
            }

            getCarContext().requestPermissions(Collections.singletonList(Manifest.permission.ACCESS_FINE_LOCATION),
                    (granted, rejected) -> initializeEngine(service, rejected));
        }

        private void initializeEngine(NavitCarAppService service, List<String> rejectedPermissions) {
            if (!getLifecycle().getCurrentState().isAtLeast(Lifecycle.State.CREATED)) {
                return;
            }
            if (!Navit.initializeCarEngine(getCarContext(), service)) {
                invalidate();
                return;
            }
            if (!rejectedPermissions.isEmpty()) {
                getCarContext().getCarService(AppManager.class).showToast(
                        getCarContext().getString(R.string.car_location_permission_denied),
                        android.widget.Toast.LENGTH_LONG);
            }
            Intent pendingIntent = mPendingIntent;
            mPendingIntent = null;
            handleIntent(pendingIntent);
            invalidate();
        }

        void handleIntent(Intent intent) {
            if (!Navit.isEngineStarted()) {
                mPendingIntent = intent;
                return;
            }
            if (Navit.handleCarNavigationIntent(intent)) {
                mDestination = Navit.getCarDestination();
                if (!mNavigating) {
                    mNavigationManager.navigationStarted();
                    mNavigating = true;
                }
                invalidate();
            } else if (intent.getData() != null) {
                Log.w(TAG, "Ignoring unsupported or unavailable navigation intent: " + intent.getData());
                int message = Navit.isEngineStarted()
                        ? R.string.car_destination_not_supported
                        : R.string.car_open_navit_to_start;
                getCarContext().getCarService(AppManager.class)
                        .showToast(getCarContext().getString(message),
                                android.widget.Toast.LENGTH_LONG);
            }
        }

        void setNavigationMessage(String message) {
            if (message != null && !message.trim().isEmpty()) {
                mNavigationMessage = message.trim();
                invalidate();
            }
        }

        @Override
        public androidx.car.app.model.Template onGetTemplate() {
            ActionStrip actionStrip = new ActionStrip.Builder()
                    .addAction(new Action.Builder()
                            .setTitle(getCarContext().getString(R.string.car_zoom_in))
                            .setOnClickListener(() -> sendCommand(NavitCallbackHandler.CmdType.CMD_ZOOM_IN))
                            .build())
                    .addAction(new Action.Builder()
                            .setTitle(getCarContext().getString(R.string.car_zoom_out))
                            .setOnClickListener(() -> sendCommand(NavitCallbackHandler.CmdType.CMD_ZOOM_OUT))
                            .build())
                    .addAction(new Action.Builder()
                            .setTitle(getCarContext().getString(R.string.car_stop_navigation))
                            .setOnClickListener(this::stopNavigation)
                            .build())
                    .build();

            NavigationTemplate.Builder template = new NavigationTemplate.Builder()
                    .setActionStrip(actionStrip);
            if (mNavigationMessage != null) {
                template.setNavigationInfo(new MessageInfo.Builder(mNavigationMessage).build());
            } else if (mNavigating && mDestination != null) {
                template.setNavigationInfo(new MessageInfo.Builder(
                        getCarContext().getString(R.string.car_route_requested, mDestination)).build());
            } else if (!Navit.isEngineStarted()) {
                template.setNavigationInfo(new MessageInfo.Builder(
                        getCarContext().getString(R.string.car_engine_unavailable)).build());
            }
            return template.build();
        }

        private void stopNavigation() {
            if (mNavigating) {
                NavitCallbackHandler.sendCommand(NavitCallbackHandler.CmdType.CMD_CANCEL_ROUTE);
                mNavigationManager.navigationEnded();
                mNavigating = false;
                mDestination = null;
                mNavigationMessage = null;
                Navit.setCarDestination(null);
                invalidate();
            }
        }

        private String mNavigationMessage;

        private void sendCommand(NavitCallbackHandler.CmdType command) {
            if (Navit.isEngineStarted()) {
                NavitCallbackHandler.sendCommand(command);
            }
        }
    }
}
