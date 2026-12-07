// ReCaver SDK Example: Native Rust Mod with ProHook C ABI Hooking
// Credit: Quantum Creeper / Aevora Labs

use std::ffi::{CStr, CString};
use std::os::raw::{c_char, c_float, c_void};
use std::sync::atomic::{AtomicPtr, AtomicU64, Ordering};

type PHHook = *mut c_void;

extern "C" {
    fn ProHookInit(is_init_linker: bool);
    fn ProHookGetInfo() -> *const c_char;
    fn ProHookGetLibBias(lib_name: *const c_char) -> usize;
    fn ProHookByName(
        lib_name: *const c_char,
        sym_name: *const c_char,
        new_func: *mut c_void,
        old_func: *mut *mut c_void,
        cb: *const c_void,
    ) -> PHHook;
    fn ProHookDelete(hook: PHHook);
}

static TICK_HOOK: AtomicPtr<c_void> = AtomicPtr::new(std::ptr::null_mut());
static ORIG_TICK: AtomicPtr<c_void> = AtomicPtr::new(std::ptr::null_mut());
static TICK_COUNT: AtomicU64 = AtomicU64::new(0);

extern "C" fn detour_tick(this_ptr: *mut c_void, dt: c_float) {
    let n = TICK_COUNT.fetch_add(1, Ordering::Relaxed) + 1;
    if n % 600 == 1 {
        eprintln!("[HelloReCaver-Rust] Tick #{n} (dt={dt:.4})");
    }
    let orig = ORIG_TICK.load(Ordering::Acquire);
    if !orig.is_null() {
        let orig_fn: extern "C" fn(*mut c_void, c_float) = unsafe { std::mem::transmute(orig) };
        orig_fn(this_ptr, dt);
    }
}

#[no_mangle]
pub extern "C" fn recaver_mod_init() {
    unsafe {
        ProHookInit(false);
        let info = ProHookGetInfo();
        if !info.is_null() {
            let s = CStr::from_ptr(info).to_string_lossy();
            eprintln!("[HelloReCaver-Rust] {s}");
        }
        let bias = ProHookGetLibBias(std::ptr::null());
        eprintln!("[HelloReCaver-Rust] Host load bias: 0x{bias:x}");

        let sym = CString::new("_ZN5Caver3Mod9ModLoader4TickEfPNS_18GameViewControllerE").unwrap();
        let mut orig: *mut c_void = std::ptr::null_mut();
        let hook = ProHookByName(
            std::ptr::null(),
            sym.as_ptr(),
            detour_tick as *mut c_void,
            &mut orig,
            std::ptr::null(),
        );
        if !hook.is_null() {
            ORIG_TICK.store(orig, Ordering::Release);
            TICK_HOOK.store(hook, Ordering::Release);
            eprintln!("[HelloReCaver-Rust] ProHook detour installed.");
        } else {
            eprintln!("[HelloReCaver-Rust] Target symbol not found; passive mode.");
        }
    }
}

#[no_mangle]
pub extern "C" fn recaver_mod_shutdown() {
    let hook = TICK_HOOK.swap(std::ptr::null_mut(), Ordering::AcqRel);
    if !hook.is_null() {
        unsafe { ProHookDelete(hook) };
    }
    let total = TICK_COUNT.load(Ordering::Relaxed);
    eprintln!("[HelloReCaver-Rust] Shutdown complete (ticks observed: {total}).");
}
