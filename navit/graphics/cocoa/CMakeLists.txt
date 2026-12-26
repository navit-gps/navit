# UIKit draws UTF-8 labels with Core Text. The desktop branch uses Cocoa and iconv.
if (USE_UIKIT)
	set(graphics_cocoa_LIBS "-framework Foundation" "-framework UIKit" "-framework CoreGraphics" "-framework CoreText")
else()
	set(graphics_cocoa_LIBS "-framework Cocoa" "-liconv")
endif()
module_add_library(graphics_cocoa graphics_cocoa.m)
