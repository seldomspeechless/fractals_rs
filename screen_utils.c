#include "screen_utils.h"
#include <stddef.h>

#if defined(_WIN32)
    #include <windows.h>
#elif defined(__APPLE__)
    #include <CoreGraphics/CoreGraphics.h>
#else
    #include <X11/Xlib.h>
    #include <X11/extensions/Xrandr.h> // Required for per-monitor logic
#endif

void get_resolution(int *width, int *height) {
    if (width == NULL || height == NULL) return;

#if defined(_WIN32)
    // Windows: SM_CXSCREEN/SM_CYSCREEN returns the primary monitor by default
    *width  = GetSystemMetrics(SM_CXSCREEN);
    *height = GetSystemMetrics(SM_CYSCREEN);

#elif defined(__APPLE__)
    // Apple: CGMainDisplayID() specifically targets the primary display
    CGRect mainDisplayRect = CGDisplayBounds(CGMainDisplayID());
    *width  = (int)mainDisplayRect.size.width;
    *height = (int)mainDisplayRect.size.height;

#else
    // Linux/X11/XWayland: Using Xrandr to find the first physical monitor
    Display *d = XOpenDisplay(NULL);
    if (d) {
        Window root = RootWindow(d, 0);
        XRRScreenResources *res = XRRGetScreenResourcesCurrent(d, root);

        if (res && res->noutput > 0) {
            // Get info for the first output (index 0)
            XRROutputInfo *output_info = XRRGetOutputInfo(d, res, res->outputs[0]);

            if (output_info && output_info->crtc) {
                XRRCrtcInfo *crtc_info = XRRGetCrtcInfo(d, res, output_info->crtc);
                if (crtc_info) {
                    *width  = crtc_info->width;
                    *height = crtc_info->height;
                    XRRFreeCrtcInfo(crtc_info);
                }
            }
            XRRFreeOutputInfo(output_info);
        } else {
            // Fallback to default behavior if Xrandr fails
            Screen *s = DefaultScreenOfDisplay(d);
            *width  = s->width;
            *height = s->height;
        }
        XRRFreeScreenResources(res);
        XCloseDisplay(d);
    } else {
        *width = 0;
        *height = 0;
    }
#endif
}
