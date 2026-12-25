# AVFoundation provides the public speech API on iOS.
set(speech_iphone_LIBS "-framework AVFoundation" "-framework Foundation")
module_add_library(speech_iphone speech_iphone.m)
