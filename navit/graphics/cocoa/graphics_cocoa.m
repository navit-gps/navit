#include <glib.h>
#include "config.h"
#include "config_.h"
#include "debug.h"
#include "plugin.h"
#include "point.h"
#include "window.h"
#include "graphics.h"
#include "event.h"
#include "item.h"
#include "callback.h"
#include "color.h"
#include <iconv.h>

#import <TargetConditionals.h>
#if TARGET_OS_IOS
#    define USE_UIKIT 1
#else
#    define USE_UIKIT 0
#endif

#if USE_UIKIT
#    import <UIKit/UIKit.h>
#    import <CoreText/CoreText.h>
#    define NSRect CGRect
#    define NSMakeRect CGRectMake
#    define REVERSE_Y 0

CGContextRef current_context(void) {
    return UIGraphicsGetCurrentContext();
}

#else
#    import <Cocoa/Cocoa.h>
#    define UIView NSView
#    define UIViewController NSViewController
#    define UIApplicationDelegate NSApplicationDelegate
#    define UIWindow NSWindow
#    define UIApplication NSApplication
#    define UIApplicationMain(a, b, c, d) NSApplicationMain(a, b)
#    define UIScreen NSScreen
#    define UIEvent NSEvent
#    define applicationFrame frame
#    define REVERSE_Y 1

CGContextRef current_context(void) {
    return [[NSGraphicsContext currentContext] graphicsPort];
}

#endif

@interface NavitView : UIView {
  @public
    struct graphics_priv *graphics;
}

@end

static struct graphics_priv {
    struct window win;
    NavitView *view;
    CGLayerRef layer;
    CGContextRef layer_context;
    struct callback_list *cbl;
    struct point p, pclean;
    int w, h, wraparound, overlay_disabled, cleanup;
    struct graphics_priv *parent, *next, *overlays;
} *global_graphics_cocoa;

#if !USE_UIKIT
static iconv_t utf8_macosroman;
#endif

struct graphics_gc_priv {
    CGFloat rgba[4];
    int w;
};

struct graphics_font_priv {
    int size;
    char *name;
};

struct graphics_image_priv {
    CGImageRef image;
    int width;
    int height;
};

@implementation NavitView

- (void)drawRect:(NSRect)rect {
    struct graphics_priv *gr = NULL;
#if 0
    NSLog(@"NavitView:drawRect...");
#endif

    CGContextRef X = current_context();

    if (!graphics || !graphics->layer)
        return;
    CGContextDrawLayerAtPoint(X, CGPointZero, graphics->layer);
    if (!graphics->overlay_disabled)
        gr = graphics->overlays;
    while (gr) {
        if (!gr->overlay_disabled) {
            struct CGPoint pc;
            pc.x = gr->p.x;
            pc.y = gr->p.y;
            if (gr->wraparound) {
                if (pc.x < 0)
                    pc.x += graphics->w;
                if (pc.y < 0)
                    pc.y += graphics->h;
            }
#if REVERSE_Y
            pc.y = graphics->h - pc.y - gr->h;
#endif
            dbg(1, "draw %dx%d at %f,%f", gr->w, gr->h, pc.x, pc.y);
            CGContextDrawLayerAtPoint(X, pc, gr->layer);
        }
        gr = gr->next;
    }
}

#if USE_UIKIT
- (void)touchesBegan:(NSSet *)touches withEvent:(UIEvent *)event {
    NSArray *arr = touches.allObjects;
    UITouch *touch = [arr objectAtIndex:0];
    struct CGPoint pc = [touch locationInView:self];
    struct point p;
    p.x = pc.x;
    p.y = pc.y;
    dbg(lvl_debug, "Enter count=%lu %d %d", (unsigned long)touches.count, p.x, p.y);
    callback_list_call_attr_3(graphics->cbl, attr_button, GINT_TO_POINTER(1), GINT_TO_POINTER(1), (void *)&p);
}

- (void)touchesCancelled:(NSSet *)touches withEvent:(UIEvent *)event {
    NSArray *arr = touches.allObjects;
    UITouch *touch = [arr objectAtIndex:0];
    struct CGPoint pc = [touch locationInView:self];
    struct point p;
    p.x = pc.x;
    p.y = pc.y;
    dbg(lvl_debug, "Enter count=%lu %d %d", (unsigned long)touches.count, p.x, p.y);
    callback_list_call_attr_3(graphics->cbl, attr_button, GINT_TO_POINTER(0), GINT_TO_POINTER(1), (void *)&p);
}

- (void)touchesEnded:(NSSet *)touches withEvent:(UIEvent *)event {
    NSArray *arr = touches.allObjects;
    UITouch *touch = [arr objectAtIndex:0];
    struct CGPoint pc = [touch locationInView:self];
    struct point p;
    p.x = pc.x;
    p.y = pc.y;
    dbg(lvl_debug, "Enter count=%lu %d %d", (unsigned long)touches.count, p.x, p.y);
    callback_list_call_attr_3(graphics->cbl, attr_button, GINT_TO_POINTER(0), GINT_TO_POINTER(1), (void *)&p);
}

- (void)touchesMoved:(NSSet *)touches withEvent:(UIEvent *)event {
    NSArray *arr = touches.allObjects;
    UITouch *touch = [arr objectAtIndex:0];
    struct CGPoint pc = [touch locationInView:self];
    struct point p;
    p.x = pc.x;
    p.y = pc.y;
    dbg(lvl_debug, "Enter count=%lu %d %d", (unsigned long)touches.count, p.x, p.y);
    callback_list_call_attr_1(graphics->cbl, attr_motion, (void *)&p);
}

#else
- (void)mouseDown:(UIEvent *)theEvent {
    struct point p;
    p.x = theEvent.locationInWindow.x;
    p.y = graphics->h - theEvent.locationInWindow.y;

    dbg(1, "Enter %d %d", p.x, p.y);
    callback_list_call_attr_3(graphics->cbl, attr_button, GINT_TO_POINTER(1), GINT_TO_POINTER(1), (void *)&p);
}

- (void)mouseUp:(UIEvent *)theEvent {
    struct point p;
    p.x = theEvent.locationInWindow.x;
    p.y = graphics->h - theEvent.locationInWindow.y;

    dbg(1, "Enter %d %d", p.x, p.y);
    callback_list_call_attr_3(graphics->cbl, attr_button, GINT_TO_POINTER(0), GINT_TO_POINTER(1), (void *)&p);
}

- (void)mouseDragged:(UIEvent *)theEvent {
    struct point p;
    p.x = theEvent.locationInWindow.x;
    p.y = graphics->h - theEvent.locationInWindow.y;

    dbg(1, "Enter %d %d", p.x, p.y);
    callback_list_call_attr_1(graphics->cbl, attr_motion, (void *)&p);
}
#endif

- (void)dealloc {
    [super dealloc];
}

@end

@interface NavitViewController : UIViewController {
    NSRect frame;
    CGLayerRef layer;
}

@property(nonatomic) NSRect frame;

- (id)init_withFrame:(NSRect)_frame;

@end

@implementation NavitViewController

@synthesize frame;

- (id)init_withFrame:(NSRect)_frame {
    NSLog(@"init with frame\n");
    frame = _frame;
    return [self init];
}

static void free_graphics(struct graphics_priv *gr) {
    if (gr->layer) {
        CGLayerRelease(gr->layer);
        gr->layer = NULL;
    }
}

static void setup_graphics(struct graphics_priv *gr) {
    CGRect lr = CGRectMake(0, 0, gr->w, gr->h);
#if USE_UIKIT
    /* Navit initializes its layers before UIKit calls drawRect:. */
    CGColorSpaceRef space = CGColorSpaceCreateDeviceRGB();
    CGContextRef context = CGBitmapContextCreate(NULL, 1, 1, 8, 0, space, kCGImageAlphaPremultipliedLast);
    CGColorSpaceRelease(space);
    gr->layer = CGLayerCreateWithContext(context, lr.size, NULL);
    CGContextRelease(context);
#else
    gr->layer = CGLayerCreateWithContext(current_context(), lr.size, NULL);
#endif
    gr->layer_context = CGLayerGetContext(gr->layer);
#if REVERSE_Y
    CGContextScaleCTM(gr->layer_context, 1, -1);
    CGContextTranslateCTM(gr->layer_context, 0, -gr->h);
#endif
    CGContextSetRGBFillColor(gr->layer_context, 0, 0, 0, 0);
    CGContextSetRGBStrokeColor(gr->layer_context, 0, 0, 0, 0);
    CGContextClearRect(gr->layer_context, lr);
}

/** Reallocate the backing layer only when its dimensions change. */
static void resize_layer(struct graphics_priv *gr, int w, int h) {
    if (gr->w == w && gr->h == h)
        return;
    free_graphics(gr);
    gr->w = w;
    gr->h = h;
    setup_graphics(gr);
}

- (void)loadView {
    NSLog(@"loadView");
#if USE_UIKIT
    UIView *container = [[UIView alloc] initWithFrame:frame];
    NavitView *myV = [[NavitView alloc] initWithFrame:CGRectZero];
    UILayoutGuide *safeArea = container.safeAreaLayoutGuide;

    container.backgroundColor = UIColor.blackColor;
    self.view = container;
    myV->graphics = global_graphics_cocoa;
    if (global_graphics_cocoa)
        global_graphics_cocoa->view = myV;

    /* Keep drawing and touch coordinates local to the same unobstructed view. */
    myV.translatesAutoresizingMaskIntoConstraints = NO;
    [container addSubview:myV];
    [NSLayoutConstraint activateConstraints:@[
        [myV.topAnchor constraintEqualToAnchor:safeArea.topAnchor],
        [myV.bottomAnchor constraintEqualToAnchor:safeArea.bottomAnchor],
        [myV.leadingAnchor constraintEqualToAnchor:safeArea.leadingAnchor],
        [myV.trailingAnchor constraintEqualToAnchor:safeArea.trailingAnchor]
    ]];
    [myV release];
    [container release];
#else
    NavitView *myV = [NavitView alloc];

    if (global_graphics_cocoa) {
        global_graphics_cocoa->view = myV;
        myV->graphics = global_graphics_cocoa;
        global_graphics_cocoa->w = frame.size.width;
        global_graphics_cocoa->h = frame.size.height;
        setup_graphics(global_graphics_cocoa);
    }

    [myV initWithFrame:frame];

    [self setView:myV];

    [myV release];
#endif
}

#if USE_UIKIT
/** Notify Navit after UIKit has laid out the safe area, including after rotation. */
- (void)viewDidLayoutSubviews {
    struct graphics_priv *gr = global_graphics_cocoa;
    CGSize size;
    int width, height;

    [super viewDidLayoutSubviews];
    if (!gr || !self.view.window)
        return;
    size = gr->view.bounds.size;
    width = (int)size.width;
    height = (int)size.height;
    if (width <= 0 || height <= 0 || (width == gr->w && height == gr->h))
        return;

    resize_layer(gr, width, height);
    callback_list_call_attr_2(gr->cbl, attr_resize, GINT_TO_POINTER(width), GINT_TO_POINTER(height));
    [gr->view setNeedsDisplay];
}
#endif

- (void)didReceiveMemoryWarning {
    dbg(lvl_debug, "enter");
}

- (void)viewDidUnload {
    /* Release any retained subviews of the main view. */
}

- (void)dealloc {
    [super dealloc];
}

@end

@class NavitViewController;

@interface NavitAppDelegate : NSObject <UIApplicationDelegate> {
    UIWindow *window;
    NavitViewController *viewController;
}

@property(nonatomic, retain) /*IBOutlet*/ UIWindow *window;
@property(nonatomic, retain) /*IBOutlet*/ NavitViewController *viewController;

@end

@implementation NavitAppDelegate

@synthesize window;
@synthesize viewController;

#if USE_UIKIT
- (BOOL)application:(UIApplication *)application didFinishLaunchingWithOptions:(NSDictionary *)launchOptions {
#else
- (void)applicationDidFinishLaunching:(NSNotification *)aNotification {
#endif
#if USE_UIKIT
    CGRect appFrame = UIScreen.mainScreen.bounds;
#else
    NSRect appFrame = [UIScreen mainScreen].applicationFrame;
#endif

    NSRect windowRect = NSMakeRect(0, 0, appFrame.size.width, appFrame.size.height);

    NSLog(@"DidFinishLaunching\n");
    self.viewController = [[[NavitViewController alloc] init_withFrame:appFrame] autorelease];

#if USE_UIKIT
    self.window = [[[UIWindow alloc] initWithFrame:windowRect] autorelease];
#else
    self.window = [[[UIWindow alloc] initWithContentRect:windowRect
                                               styleMask:NSBorderlessWindowMask
                                                 backing:NSBackingStoreBuffered
                                                   defer:NO] autorelease];
#endif
#if USE_UIKIT
    window.rootViewController = viewController;
    [window makeKeyAndVisible];
#else
    NSWindowController *controller = [[NSWindowController alloc] initWithWindow:window];
    utf8_macosroman = iconv_open("MACROMAN", "UTF-8");
    NSLog(@"Setting view\n");
    [viewController loadView];
    [window setContentView:viewController.view];
    [controller setWindow:window];
    [controller showWindow:nil];

    if (global_graphics_cocoa) {
        callback_list_call_attr_2(global_graphics_cocoa->cbl, attr_resize, GINT_TO_POINTER((int)appFrame.size.width),
                                  GINT_TO_POINTER((int)appFrame.size.height));
    }
#endif
#if USE_UIKIT
    return YES;
#endif
}

- (void)dealloc {
    [viewController release];
    [window release];
    [super dealloc];
}

@end

static void draw_mode(struct graphics_priv *gr, enum draw_mode_num mode) {
    if (mode == draw_mode_end) {
        dbg(1, "end %p", gr);
#if USE_UIKIT
        /* The map view composites its overlays, including changes between map redraws. */
        [(gr->parent ? gr->parent : gr)->view setNeedsDisplay];
#else
        if (!gr->parent)
            [gr->view display];
#endif
    }
}

static void draw_lines(struct graphics_priv *gr, struct graphics_gc_priv *gc, struct point *p, int count) {
    CGPoint *points = g_alloca(sizeof(*points) * count);
    int i;
    for (i = 0; i < count; i++) {
        points[i].x = p[i].x;
        points[i].y = p[i].y;
    }
    CGContextSetStrokeColor(gr->layer_context, gc->rgba);
    CGContextSetLineWidth(gr->layer_context, gc->w);
    CGContextSetLineCap(gr->layer_context, kCGLineCapRound);
    CGContextBeginPath(gr->layer_context);
    CGContextAddLines(gr->layer_context, points, count);
    CGContextStrokePath(gr->layer_context);
}

static void draw_polygon(struct graphics_priv *gr, struct graphics_gc_priv *gc, struct point *p, int count) {
    CGPoint *points = g_alloca(sizeof(*points) * count);
    int i;
    for (i = 0; i < count; i++) {
        points[i].x = p[i].x;
        points[i].y = p[i].y;
    }
    CGContextSetFillColor(gr->layer_context, gc->rgba);
    CGContextBeginPath(gr->layer_context);
    CGContextAddLines(gr->layer_context, points, count);
    CGContextFillPath(gr->layer_context);
}

static void draw_rectangle(struct graphics_priv *gr, struct graphics_gc_priv *gc, struct point *p, int w, int h) {
    CGRect lr = CGRectMake(p->x, p->y, w, h);
    if (p->x <= 0 && p->y <= 0 && p->x + w + 1 >= gr->w && p->y + h + 1 >= gr->h) {
        dbg(1, "clear %p %dx%d", gr, w, h);
        free_graphics(gr);
        setup_graphics(gr);
    }
    CGContextSetFillColor(gr->layer_context, gc->rgba);
    CGContextFillRect(gr->layer_context, lr);
}

static void draw_text(struct graphics_priv *gr, struct graphics_gc_priv *fg, struct graphics_gc_priv *bg,
                      struct graphics_font_priv *font, char *text, struct point *p, int dx, int dy) {
#if USE_UIKIT
    NSString *string = [NSString stringWithUTF8String:text];
    UIFont *uiFont;
    UIColor *color;
    NSAttributedString *label;
    CTLineRef line;
    CGContextRef context = gr->layer_context;

    if (!string)
        return;
    uiFont = [UIFont systemFontOfSize:font->size / 16.0];
    color = [UIColor colorWithRed:fg->rgba[0] green:fg->rgba[1] blue:fg->rgba[2] alpha:fg->rgba[3]];
    label = [[NSAttributedString alloc]
        initWithString:string
            attributes:@{NSFontAttributeName : uiFont, NSForegroundColorAttributeName : color}];
    line = CTLineCreateWithAttributedString((CFAttributedStringRef)label);
    CGContextSaveGState(context);
    /* Core Text can change the text matrix while drawing a line. */
    CGContextConcatCTM(context,
                       CGAffineTransformMake(dx / 65536.0, dy / 65536.0, dy / 65536.0, -dx / 65536.0, p->x, p->y));
    CGContextSetTextMatrix(context, CGAffineTransformIdentity);
    CGContextSetTextPosition(context, 0, 0);
    CTLineDraw(line, context);
    CGContextRestoreGState(context);
    CFRelease(line);
    [label release];
#else
    size_t len, inlen = strlen(text) + 1, outlen = strlen(text) + 1;
    char *outb = g_alloca(outlen);
    char *inp = text, *outp = outb;
    CGAffineTransform xform;

    len = iconv(utf8_macosroman, &inp, &inlen, &outp, &outlen);

    CGContextSetFillColor(gr->layer_context, fg->rgba);

    CGContextSelectFont(gr->layer_context, font->name, font->size / 16.0, kCGEncodingMacRoman);
    CGContextSetTextDrawingMode(gr->layer_context, kCGTextFill);
    xform = CGAffineTransformMake(dx / 65536.0, dy / 65536.0, dy / 65536.0, -dx / 65536.0, 0.0f, 0.0f);
    CGContextSetTextMatrix(gr->layer_context, xform);
    CGContextShowTextAtPoint(gr->layer_context, p->x, p->y, outb, strlen(outb));
#endif
}

static void draw_image(struct graphics_priv *gr, struct graphics_gc_priv *fg, struct point *p,
                       struct graphics_image_priv *img) {
    CGRect rect = CGRectMake(0, 0, img->width, img->height);
    CGContextSaveGState(gr->layer_context);
    CGContextTranslateCTM(gr->layer_context, p->x, p->y + img->height);
    CGContextScaleCTM(gr->layer_context, 1.0, -1.0);
    CGContextDrawImage(gr->layer_context, rect, img->image);
    CGContextRestoreGState(gr->layer_context);
}

static void font_destroy(struct graphics_font_priv *font) {
    g_free(font);
}

static struct graphics_font_methods font_methods = {font_destroy};

static void draw_drag(struct graphics_priv *gr, struct point *p) {
    if (!gr->cleanup) {
        gr->pclean = gr->p;
        gr->cleanup = 1;
    }
    if (p)
        gr->p = *p;
    else {
        gr->p.x = 0;
        gr->p.y = 0;
    }
}

static struct graphics_font_priv *font_new(struct graphics_priv *gr, struct graphics_font_methods *meth, char *font,
                                           int size, int flags) {
    struct graphics_font_priv *ret = g_new0(struct graphics_font_priv, 1);
    *meth = font_methods;

    ret->size = size;
    ret->name = "Helvetica";
    return ret;
}

static void gc_destroy(struct graphics_gc_priv *gc) {
    g_free(gc);
}

static void gc_set_linewidth(struct graphics_gc_priv *gc, int w) {
    gc->w = w;
}

static void gc_set_dashes(struct graphics_gc_priv *gc, int w, int offset, unsigned char *dash_list, int n) {
}

static void gc_set_foreground(struct graphics_gc_priv *gc, struct color *c) {
    gc->rgba[0] = c->r / 65535.0;
    gc->rgba[1] = c->g / 65535.0;
    gc->rgba[2] = c->b / 65535.0;
    gc->rgba[3] = c->a / 65535.0;
}

static void gc_set_background(struct graphics_gc_priv *gc, struct color *c) {
}

static struct graphics_gc_methods gc_methods = {
    gc_destroy, gc_set_linewidth, gc_set_dashes, gc_set_foreground, gc_set_background,
};

static struct graphics_gc_priv *gc_new(struct graphics_priv *gr, struct graphics_gc_methods *meth) {
    struct graphics_gc_priv *gc = g_new(struct graphics_gc_priv, 1);
    gc->w = 1;

    *meth = gc_methods;
    return gc;
}

static void background_gc(struct graphics_priv *gr, struct graphics_gc_priv *gc) {
}

static struct graphics_priv *overlay_new(struct graphics_priv *gr, struct graphics_methods *meth, struct point *p,
                                         int w, int h, int wraparound);

static struct graphics_image_priv *image_new(struct graphics_priv *gra, struct graphics_image_methods *meth, char *path,
                                             int *w, int *h, struct point *hot, int rotation) {
    NSData *data = [NSData dataWithContentsOfFile:[NSString stringWithUTF8String:path]];
    CGDataProviderRef imgDataProvider;
    CGImageRef image;
    struct graphics_image_priv *priv;

    if (!data)
        return NULL;
    imgDataProvider = CGDataProviderCreateWithCFData((CFDataRef)data);

    if (!imgDataProvider)
        return NULL;

    image = CGImageCreateWithPNGDataProvider(imgDataProvider, NULL, true, kCGRenderingIntentDefault);
    CGDataProviderRelease(imgDataProvider);
    if (!image)
        return NULL;
    /* A fallback PNG can have a different size than the requested icon. */
    priv = g_new(struct graphics_image_priv, 1);
    priv->image = image;
    priv->width = w && *w > 0 ? *w : (int)CGImageGetWidth(image);
    priv->height = h && *h > 0 ? *h : (int)CGImageGetHeight(image);
    dbg(lvl_debug, "image size %zux%zu, drawing at %dx%d", CGImageGetWidth(image), CGImageGetHeight(image), priv->width,
        priv->height);
    if (w)
        *w = priv->width;
    if (h)
        *h = priv->height;
    if (hot) {
        hot->x = priv->width / 2;
        hot->y = priv->height / 2;
    }
    return priv;
}

static void *get_data(struct graphics_priv *this, const char *type) {
    dbg(lvl_debug, "enter");
    if (strcmp(type, "window"))
        return NULL;
    return &this->win;
}

static void image_free(struct graphics_priv *gr, struct graphics_image_priv *priv) {
    CGImageRelease(priv->image);
    g_free(priv);
}

static void get_text_bbox(struct graphics_priv *gr, struct graphics_font_priv *font, char *text, int dx, int dy,
                          struct point *ret, int estimate) {
    int len = g_utf8_strlen(text, -1);
    int xMin = 0;
    int yMin = 0;
    int yMax = 13 * font->size / 256;
    int xMax = 9 * font->size * len / 256;

    ret[0].x = xMin;
    ret[0].y = -yMin;
    ret[1].x = xMin;
    ret[1].y = -yMax;
    ret[2].x = xMax;
    ret[2].y = -yMax;
    ret[3].x = xMax;
    ret[3].y = -yMin;
}

static void overlay_disable(struct graphics_priv *gr, int disabled) {
    if (gr->overlay_disabled == disabled)
        return;
    gr->overlay_disabled = disabled;
#if USE_UIKIT
    [(gr->parent ? gr->parent : gr)->view setNeedsDisplay];
#endif
}

/** Apply the new OSD geometry while preserving the contents of moved overlays. */
static void overlay_resize(struct graphics_priv *gr, struct point *p, int w, int h, int wraparound) {
    if (!gr->parent)
        return;

    gr->p = *p;
    gr->wraparound = wraparound;
    /* Core Graphics requires a nonempty layer even for a collapsed OSD item. */
    resize_layer(gr, MAX(1, w), MAX(1, h));
#if USE_UIKIT
    [gr->parent->view setNeedsDisplay];
#else
    [gr->parent->view setNeedsDisplay:YES];
#endif
}

static struct graphics_methods graphics_methods = {
    NULL,                                                        /* graphics_destroy, */
    draw_mode, draw_lines, draw_polygon,  draw_rectangle,  NULL, /* draw_circle, */
    draw_text, draw_image, NULL,                                 /* draw_image_warp, */
    draw_drag, font_new,   gc_new,        background_gc,   overlay_new,    image_new,
    get_data,  image_free, get_text_bbox, overlay_disable, overlay_resize, NULL, /* set_attr, */
};

static struct graphics_priv *overlay_new(struct graphics_priv *gr, struct graphics_methods *meth, struct point *p,
                                         int w, int h, int wraparound) {
    struct graphics_priv *ret = g_new0(struct graphics_priv, 1);
    *meth = graphics_methods;
    ret->p = *p;
    ret->parent = gr;
    ret->next = gr->overlays;
    ret->wraparound = wraparound;
    gr->overlays = ret;
    /* Allocate the overlay layer without replacing the parent map layer. */
    resize_layer(ret, MAX(1, w), MAX(1, h));
    return ret;
}

struct graphics_priv *graphics_cocoa_new(struct navit *nav, struct graphics_methods *meth, struct attr **attrs,
                                         struct callback_list *cbl) {
    struct graphics_priv *ret;
    *meth = graphics_methods;
    dbg(lvl_debug, "enter");
    if (!event_request_system("cocoa", "graphics_cocoa"))
        return NULL;
    ret = g_new0(struct graphics_priv, 1);
    ret->cbl = cbl;
    global_graphics_cocoa = ret;
    return ret;
}

static void event_cocoa_main_loop_run(void) {

    NSAutoreleasePool *pool = [[NSAutoreleasePool alloc] init];
#if USE_UIKIT
    int retval;
#endif
    dbg(lvl_debug, "enter");
#if 0
    NSArray *paths = NSSearchPathForDirectoriesInDomains(NSDocumentDirectory, NSUserDomainMask, YES);
    NSString *documentsDirectory = [paths objectAtIndex:0];
    NSString *logPath = [documentsDirectory stringByAppendingPathComponent:@"console.log"];
    freopen("/tmp/log.txt","a+",stderr);
    NSLog(@"Test\n");
#endif
#if USE_UIKIT
    dbg(lvl_debug, "calling main");
    retval = UIApplicationMain(main_argc, main_argv, nil, @"NavitAppDelegate");
    dbg(lvl_debug, "retval=%d", retval);
#else
    NavitAppDelegate *delegate = [[NavitAppDelegate alloc] init];
    NSApplication *application = [NSApplication sharedApplication];
    [application setDelegate:delegate];
    NSLog(@"Test\n");

    [NSApp run];

    [delegate release];
#endif
    [pool release];
}

@interface NavitTimer : NSObject {
  @public
    struct callback *cb;
    NSTimer *timer;
}
- (void)onTimer:(NSTimer *)theTimer;

@end

@implementation NavitTimer

- (void)onTimer:(NSTimer *)theTimer {
    callback_call_0(cb);
}

@end

struct event_idle {
    struct callback *cb;
    NSTimer *timer;
};

static struct event_timeout *event_cocoa_add_timeout(int timeout, int multi, struct callback *cb) {
    NavitTimer *ret = [[NavitTimer alloc] init];
    ret->cb = cb;
    ret->timer = [NSTimer scheduledTimerWithTimeInterval:(timeout / 1000.0)
                                                  target:ret
                                                selector:@selector(onTimer:)
                                                userInfo:nil
                                                 repeats:multi ? YES : NO];
    dbg(1, "timer=%p", ret->timer);
    return (struct event_timeout *)ret;
}

static void event_cocoa_remove_timeout(struct event_timeout *ev) {
    NavitTimer *t = (NavitTimer *)ev;

    [t->timer invalidate];
    [t release];
}

static struct event_idle *event_cocoa_add_idle(int priority, struct callback *cb) {
    NavitTimer *ret = [[NavitTimer alloc] init];
    ret->cb = cb;
    ret->timer =
        [NSTimer scheduledTimerWithTimeInterval:(0.0) target:ret selector:@selector(onTimer:) userInfo:nil repeats:YES];

    dbg(1, "timer=%p", ret->timer);
    return (struct event_idle *)ret;
}

static void event_cocoa_remove_idle(struct event_idle *ev) {
    NavitTimer *t = (NavitTimer *)ev;

    [t->timer invalidate];
    [t release];
}

static struct event_methods event_cocoa_methods = {
    event_cocoa_main_loop_run,
    NULL, /* event_cocoa_main_loop_quit, */
    NULL, /* event_cocoa_add_watch, */
    NULL, /* event_cocoa_remove_watch, */
    event_cocoa_add_timeout,
    event_cocoa_remove_timeout,
    event_cocoa_add_idle,
    event_cocoa_remove_idle,
    NULL, /* event_cocoa_call_callback, */
};

static struct event_priv *event_cocoa_new(struct event_methods *meth) {
    dbg(lvl_debug, "enter");
    *meth = event_cocoa_methods;
    return NULL;
}

void plugin_init(void) {
    dbg(lvl_debug, "enter");
    plugin_register_category_graphics("cocoa", graphics_cocoa_new);
    plugin_register_category_event("cocoa", event_cocoa_new);
}
