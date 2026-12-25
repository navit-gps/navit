/**
 * Navit, a modular navigation system.
 * Copyright (C) 2005-2008 Navit Team
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * version 2 as published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the
 * Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor,
 * Boston, MA  02110-1301, USA.
 */

#include <stdlib.h>
#include <glib.h>
#include "config.h"
#include "item.h"
#include "debug.h"
#include "plugin.h"
#include "speech.h"
#import <AVFoundation/AVFoundation.h>

/** Keep the playback session active until the last queued prompt finishes. */
@interface NavitSpeechSession : NSObject <AVSpeechSynthesizerDelegate> {
    NSUInteger pending;
}
- (BOOL)beginPrompt;
@end

@implementation NavitSpeechSession

- (BOOL)beginPrompt {
    AVAudioSession *session = [AVAudioSession sharedInstance];
    NSError *error = nil;

    if (pending == 0) {
        /* Playback works in silent mode and respects the user's selected output route. */
        if (![session setCategory:AVAudioSessionCategoryPlayback
                             mode:AVAudioSessionModeVoicePrompt
                          options:AVAudioSessionCategoryOptionMixWithOthers
                            error:&error]
            || ![session setActive:YES error:&error]) {
            dbg(lvl_error, "Cannot activate speech audio: %s", error.localizedDescription.UTF8String);
            return NO;
        }
        dbg(lvl_debug, "Speech output: %s, volume %.2f", session.currentRoute.outputs.firstObject.portType.UTF8String,
            session.outputVolume);
    }
    pending++;
    return YES;
}

- (void)endPrompt {
    NSError *error = nil;

    if (!pending)
        return;
    pending--;
    if (pending)
        return;

    /* Before iOS 26, deactivation can report IsBusy even though the session is now inactive. */
    if (![[AVAudioSession sharedInstance] setActive:NO error:&error] && error.code != AVAudioSessionErrorCodeIsBusy) {
        dbg(lvl_error, "Cannot deactivate speech audio: %s (%ld)", error.localizedDescription.UTF8String,
            (long)error.code);
    } else {
        dbg(lvl_debug, "Speech audio deactivated");
    }
}

- (void)speechSynthesizer:(AVSpeechSynthesizer *)synthesizer didFinishSpeechUtterance:(AVSpeechUtterance *)utterance {
    [self endPrompt];
}

- (void)speechSynthesizer:(AVSpeechSynthesizer *)synthesizer didCancelSpeechUtterance:(AVSpeechUtterance *)utterance {
    [self endPrompt];
}

- (void)dealloc {
    if (pending)
        [[AVAudioSession sharedInstance] setActive:NO error:NULL];
    [super dealloc];
}

@end

struct speech_priv {
    AVSpeechSynthesizer *speech;
    NavitSpeechSession *session;
};

/** Queue a UTF-8 navigation prompt for asynchronous playback by AVFoundation. */
static int speech_iphone_say(struct speech_priv *this, const char *text) {
    NSString *s = text ? [NSString stringWithUTF8String:text] : nil;

    if (!s.length || ![this->session beginPrompt])
        return 0;
    [this->speech speakUtterance:[AVSpeechUtterance speechUtteranceWithString:s]];
    return 1;
}

static void speech_iphone_destroy(struct speech_priv *this) {
    this->speech.delegate = nil;
    [this->speech stopSpeakingAtBoundary:AVSpeechBoundaryImmediate];
    [this->speech release];
    [this->session release];
    g_free(this);
}

static struct speech_methods speech_iphone_meth = {
    speech_iphone_destroy,
    speech_iphone_say,
};

static struct speech_priv *speech_iphone_new(struct speech_methods *meth, struct attr **attrs, struct attr *parent) {
    struct speech_priv *this;
    *meth = speech_iphone_meth;
    this = g_new0(struct speech_priv, 1);
    this->speech = [[AVSpeechSynthesizer alloc] init];
    this->session = [[NavitSpeechSession alloc] init];
    this->speech.delegate = this->session;
    dbg(lvl_debug, "this->speech=%p", this->speech);
    return this;
}

void plugin_init(void) {
    dbg(lvl_debug, "enter");
    plugin_register_category_speech("iphone", speech_iphone_new);
}
