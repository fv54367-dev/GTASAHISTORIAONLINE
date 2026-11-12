// CoopSA launcher: one Win32 window in Spanish (dark background, yellow accent).
// No account, no serial, no network: it stays idle until "JUGAR" is clicked, starts
// gta_sa.exe --coop from its own folder and exits (no resident process).
#![windows_subsystem = "windows"]

mod launch;
mod win32;

use win32::*;

// palette (COLORREF = 0x00BBGGRR)
const fn rgb(r: u32, g: u32, b: u32) -> u32 {
    r | (g << 8) | (b << 16)
}
const COL_BG: u32 = rgb(0, 0, 0);
const COL_YELLOW: u32 = rgb(0xF5, 0xB2, 0x18); // acento amarillo #F5B218
const COL_YELLOW_HOT: u32 = rgb(0xFF, 0xC6, 0x2E); // #FFC62E
const COL_YELLOW_DOWN: u32 = rgb(0xD9, 0x9E, 0x0F); // #D99E0F
const COL_TEXT: u32 = rgb(0xF2, 0xF1, 0xEE);
const COL_MUTED: u32 = rgb(0x9C, 0x9A, 0xA4);
const COL_BTN_TEXT: u32 = rgb(0x18, 0x12, 0x02);

const CLIENT_W: i32 = 460;
const CLIENT_H: i32 = 352;
const LOGO_RESOURCE: usize = 101;
const LOGO_SOURCE_W: i32 = 360;
const LOGO_SOURCE_H: i32 = 360;
const LOGO_W: i32 = 172;
const LOGO_H: i32 = LOGO_W;
const VERSION: &str = "0.4.43-alpha";

struct App {
    dpi: i32,
    hover: bool,
    pressed: bool,
    launching: bool,
    logo: HANDLE,
    hfont_sub: HFONT,
    hfont_btn: HFONT,
    hfont_small: HFONT,
}

unsafe fn make_font(pt: i32, dpi: i32, bold: bool) -> HFONT {
    let face = wide("Segoe UI");
    CreateFontW(
        -pt * dpi / 72,
        0,
        0,
        0,
        if bold { FW_BOLD } else { FW_NORMAL },
        0,
        0,
        0,
        DEFAULT_CHARSET,
        0,
        0,
        CLEARTYPE_QUALITY,
        FF_SWISS,
        face.as_ptr(),
    )
}

impl App {
    unsafe fn new() -> Box<App> {
        let hdc = GetDC(0 as HWND);
        let dpi = GetDeviceCaps(hdc, LOGPIXELSX).max(96);
        ReleaseDC(0 as HWND, hdc);
        Box::new(App {
            dpi,
            hover: false,
            pressed: false,
            launching: false,
            logo: LoadImageW(
                GetModuleHandleW(std::ptr::null()),
                LOGO_RESOURCE as *const u16,
                IMAGE_BITMAP,
                0,
                0,
                LR_CREATEDIBSECTION,
            ),
            hfont_sub: make_font(11, dpi, false),
            hfont_btn: make_font(14, dpi, true),
            hfont_small: make_font(8, dpi, false),
        })
    }

    // logical units (96 dpi) -> device pixels
    fn px(&self, v: i32) -> i32 {
        v * self.dpi / 96
    }

    fn button_rect(&self, cr: &RECT) -> RECT {
        RECT {
            left: self.px(48),
            top: self.px(220),
            right: cr.right - self.px(48),
            bottom: self.px(272),
        }
    }
}

unsafe fn app_ptr(hwnd: HWND) -> *mut App {
    GetWindowLongPtrW(hwnd, GWLP_USERDATA) as *mut App
}

fn point_from_lparam(lp: LPARAM) -> POINT {
    POINT {
        x: (lp & 0xFFFF) as i16 as i32,
        y: ((lp >> 16) & 0xFFFF) as i16 as i32,
    }
}

unsafe fn pt_in_btn(hwnd: HWND, pt: POINT) -> bool {
    let app = app_ptr(hwnd);
    if app.is_null() {
        return false;
    }
    let mut cr = RECT { left: 0, top: 0, right: 0, bottom: 0 };
    GetClientRect(hwnd, &mut cr);
    let rc = (*app).button_rect(&cr);
    PtInRect(&rc, pt) != 0
}

unsafe fn try_launch(hwnd: HWND) {
    let app = app_ptr(hwnd);
    if app.is_null() || (*app).launching {
        return;
    }
    (*app).launching = true;
    match launch::launch_game() {
        Ok(()) => {
            DestroyWindow(hwnd);
        }
        Err(text) => {
            (*app).launching = false;
            MessageBoxW(hwnd, wide(&text).as_ptr(), wide("CoopSA").as_ptr(), MB_OK | MB_ICONERROR);
        }
    }
}

unsafe fn paint(hwnd: HWND) {
    let app = app_ptr(hwnd);
    if app.is_null() {
        return;
    }
    let mut ps: PAINTSTRUCT = std::mem::zeroed();
    let hdc = BeginPaint(hwnd, &mut ps);
    let mut cr = RECT { left: 0, top: 0, right: 0, bottom: 0 };
    GetClientRect(hwnd, &mut cr);
    let app = &*app;

    let background = CreateSolidBrush(COL_BG);
    FillRect(hdc, &cr, background);
    DeleteObject(background as HGDIOBJ);
    SetBkMode(hdc, TRANSPARENT);

    let old_font = SelectObject(hdc, app.hfont_sub as HGDIOBJ);
    if app.logo != 0 {
        let source = CreateCompatibleDC(hdc);
        if source != 0 {
            let previous = SelectObject(source, app.logo);
            let old_mode = SetStretchBltMode(hdc, HALFTONE);
            StretchBlt(
                hdc, (cr.right - app.px(LOGO_W)) / 2, app.px(10),
                app.px(LOGO_W), app.px(LOGO_H), source, 0, 0,
                LOGO_SOURCE_W, LOGO_SOURCE_H, SRCCOPY,
            );
            SetStretchBltMode(hdc, old_mode);
            SelectObject(source, previous);
            DeleteDC(source);
        }
    } else {
        SetTextColor(hdc, COL_TEXT);
        let mut title = RECT { left: 0, top: app.px(25), right: cr.right, bottom: app.px(145) };
        DrawTextW(hdc, wide("CoopSA").as_ptr(), -1, &mut title, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
    }

    SetTextColor(hdc, COL_MUTED);
    let mut subtitle = RECT { left: 0, top: app.px(182), right: cr.right, bottom: app.px(206) };
    DrawTextW(hdc, wide("Mod cooperativo no oficial").as_ptr(), -1, &mut subtitle, DT_CENTER | DT_SINGLELINE | DT_NOPREFIX);

    // big yellow button
    let btn = (*app).button_rect(&cr);
    let color = if (*app).pressed {
        COL_YELLOW_DOWN
    } else if (*app).hover {
        COL_YELLOW_HOT
    } else {
        COL_YELLOW
    };
    let hold = CreateSolidBrush(color);
    let open = SelectObject(hdc, GetStockObject(NULL_PEN));
    let old_brush = SelectObject(hdc, hold as HGDIOBJ);
    RoundRect(hdc, btn.left, btn.top, btn.right, btn.bottom, app.px(14), app.px(14));
    SelectObject(hdc, old_brush);
    SelectObject(hdc, open);
    DeleteObject(hold as HGDIOBJ);
    SelectObject(hdc, (*app).hfont_btn as HGDIOBJ);
    SetTextColor(hdc, COL_BTN_TEXT);
    let mut rb = btn;
    DrawTextW(hdc, wide("JUGAR GTA SAN ANDREAS").as_ptr(), -1, &mut rb, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

    SelectObject(hdc, app.hfont_small as HGDIOBJ);
    SetTextColor(hdc, COL_MUTED);
    let footer = RECT { left: app.px(24), top: cr.bottom - app.px(28), right: cr.right - app.px(24), bottom: cr.bottom - app.px(8) };
    let mut credit = footer;
    DrawTextW(hdc, wide("COOPSA 2026").as_ptr(), -1, &mut credit, DT_SINGLELINE | DT_NOPREFIX);
    let mut version = footer;
    DrawTextW(hdc, wide(VERSION).as_ptr(), -1, &mut version, DT_RIGHT | DT_SINGLELINE | DT_NOPREFIX);

    SelectObject(hdc, old_font);
    EndPaint(hwnd, &ps);
}

unsafe extern "system" fn wndproc(hwnd: HWND, msg: UINT, wp: WPARAM, lp: LPARAM) -> LRESULT {
    match msg {
        WM_CREATE => {
            let app = Box::into_raw(App::new());
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, app as LONG_PTR);
            // size and center the window around the wanted client area
            let mut rc = RECT {
                left: 0,
                top: 0,
                right: CLIENT_W * (*app).dpi / 96,
                bottom: CLIENT_H * (*app).dpi / 96,
            };
            let style = GetWindowLongW(hwnd, GWL_STYLE) as u32;
            AdjustWindowRect(&mut rc, style, FALSE);
            let w = rc.right - rc.left;
            let h = rc.bottom - rc.top;
            let x = (GetSystemMetrics(SM_CXSCREEN) - w) / 2;
            let y = (GetSystemMetrics(SM_CYSCREEN) - h) / 2;
            SetWindowPos(hwnd, 0 as HWND, x, y, w, h, SWP_NOZORDER);
            0
        }
        WM_DESTROY => {
            let app = app_ptr(hwnd);
            if !app.is_null() {
                if (*app).logo != 0 {
                    DeleteObject((*app).logo);
                }
                DeleteObject((*app).hfont_sub as HGDIOBJ);
                DeleteObject((*app).hfont_btn as HGDIOBJ);
                DeleteObject((*app).hfont_small as HGDIOBJ);
                drop(Box::from_raw(app));
            }
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
            PostQuitMessage(0);
            0
        }
        WM_PAINT => {
            paint(hwnd);
            0
        }
        WM_ERASEBKGND => 1,
        WM_KEYDOWN => {
            let vk = wp as u32;
            if vk == VK_RETURN || vk == VK_SPACE {
                try_launch(hwnd);
            }
            0
        }
        WM_MOUSEMOVE => {
            let pt = point_from_lparam(lp);
            let over = pt_in_btn(hwnd, pt);
            let app = app_ptr(hwnd);
            if !app.is_null() {
                if (*app).hover != over {
                    (*app).hover = over;
                    InvalidateRect(hwnd, std::ptr::null(), FALSE);
                }
                if over {
                    let mut tme = TRACKMOUSEEVENT {
                        cbSize: std::mem::size_of::<TRACKMOUSEEVENT>() as DWORD,
                        dwFlags: TME_LEAVE,
                        hwndTrack: hwnd,
                        dwHoverTime: 0,
                    };
                    TrackMouseEvent(&mut tme);
                }
            }
            0
        }
        WM_MOUSELEAVE => {
            let app = app_ptr(hwnd);
            if !app.is_null() && (*app).hover {
                (*app).hover = false;
                InvalidateRect(hwnd, std::ptr::null(), FALSE);
            }
            0
        }
        WM_LBUTTONDOWN => {
            let pt = point_from_lparam(lp);
            if pt_in_btn(hwnd, pt) {
                let app = app_ptr(hwnd);
                if !app.is_null() {
                    (*app).pressed = true;
                    InvalidateRect(hwnd, std::ptr::null(), FALSE);
                }
                SetCapture(hwnd);
            }
            0
        }
        WM_LBUTTONUP => {
            let pt = point_from_lparam(lp);
            let app = app_ptr(hwnd);
            if !app.is_null() && (*app).pressed {
                (*app).pressed = false;
                if pt_in_btn(hwnd, pt) {
                    try_launch(hwnd);
                }
                InvalidateRect(hwnd, std::ptr::null(), FALSE);
            }
            ReleaseCapture();
            0
        }
        WM_SETCURSOR => {
            if (lp & 0xFFFF) as isize == HTCLIENT {
                let mut pt = POINT { x: 0, y: 0 };
                GetCursorPos(&mut pt);
                ScreenToClient(hwnd, &mut pt);
                let hand = pt_in_btn(hwnd, pt);
                SetCursor(LoadCursorW(0 as HINSTANCE, (if hand { IDC_HAND } else { IDC_ARROW }) as *const u16));
                return 1;
            }
            DefWindowProcW(hwnd, msg, wp, lp)
        }
        _ => DefWindowProcW(hwnd, msg, wp, lp),
    }
}

fn main() {
    unsafe {
        let hinstance = GetModuleHandleW(std::ptr::null());
        let class_name = wide("CoopSA");
        let mut wc: WNDCLASSW = std::mem::zeroed();
        wc.style = CS_HREDRAW | CS_VREDRAW;
        wc.lpfnWndProc = Some(wndproc);
        wc.hInstance = hinstance;
        wc.hIcon = LoadIconW(hinstance, 1isize as *const u16);
        wc.hCursor = LoadCursorW(0 as HINSTANCE, IDC_ARROW as *const u16);
        wc.hbrBackground = CreateSolidBrush(COL_BG);
        wc.lpszClassName = class_name.as_ptr();
        RegisterClassW(&wc);

        let hwnd = CreateWindowExW(
            0,
            class_name.as_ptr(),
            wide("CoopSA").as_ptr(),
            WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
            CW_USEDEFAULT,
            CW_USEDEFAULT,
            CW_USEDEFAULT,
            CW_USEDEFAULT,
            0 as HWND,
            0 as HMENU,
            hinstance,
            std::ptr::null(),
        );
        if hwnd == 0 {
            std::process::exit(1);
        }
        let small_icon = LoadImageW(
            hinstance, 1usize as *const u16, IMAGE_ICON,
            GetSystemMetrics(SM_CXSMICON), GetSystemMetrics(SM_CYSMICON), LR_SHARED,
        );
        if small_icon != 0 {
            SendMessageW(hwnd, WM_SETICON, ICON_SMALL, small_icon);
        }

        let dark_mode: BOOL = TRUE;
        DwmSetWindowAttribute(hwnd, DWMWA_USE_IMMERSIVE_DARK_MODE, (&dark_mode as *const BOOL).cast(), 4);
        for (attribute, color) in [(DWMWA_CAPTION_COLOR, COL_BG), (DWMWA_TEXT_COLOR, COL_TEXT)] {
            DwmSetWindowAttribute(hwnd, attribute, (&color as *const u32).cast(), 4);
        }
        ShowWindow(hwnd, SW_SHOW);
        UpdateWindow(hwnd);

        let mut msg: MSG = std::mem::zeroed();
        while GetMessageW(&mut msg, 0 as HWND, 0, 0) > 0 {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }
}
