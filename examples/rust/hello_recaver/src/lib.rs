// ReCaver SDK example: native Rust mod using the optional ProHook C ABI.
// Credit: Quantum Creeper / Aevora Labs

use std::os::raw::{c_char, c_void};
use std::ptr;
use std::sync::atomic::{AtomicPtr, AtomicU64, Ordering};

type Install = unsafe extern "C" fn(*mut c_void, *mut c_void, *mut *mut c_void) -> *mut c_void;
type Delete = unsafe extern "C" fn(*mut c_void);
// Nonstatic ModLoader::Tick(float, GameViewController*): include implicit this.
type Tick = unsafe extern "C" fn(*mut c_void, f32, *mut c_void);

static TICK_HOOK: AtomicPtr<c_void> = AtomicPtr::new(ptr::null_mut());
static ORIG_TICK: AtomicPtr<c_void> = AtomicPtr::new(ptr::null_mut());
static DELETE_HOOK: AtomicPtr<c_void> = AtomicPtr::new(ptr::null_mut());
static TICK_COUNT: AtomicU64 = AtomicU64::new(0);

#[cfg(windows)]
#[link(name = "kernel32")]
extern "system" {
    fn GetModuleHandleW(name: *const u16) -> *mut c_void;
    fn GetProcAddress(module: *mut c_void, name: *const c_char) -> *mut c_void;
}

#[cfg(not(windows))]
#[link(name = "dl")]
extern "C" {
    fn dlsym(handle: *mut c_void, name: *const c_char) -> *mut c_void;
    #[cfg(target_os = "android")]
    fn dlopen(name: *const c_char, flags: i32) -> *mut c_void;
    #[cfg(target_os = "android")]
    fn dlclose(handle: *mut c_void) -> i32;
}

// The original Android 32-bit ABI uses different RTLD_DEFAULT/RTLD_NOW
// constants than Android ARM64/Linux; see NDK dlfcn.h.
#[cfg(all(target_os = "android", target_pointer_width = "32"))]
const RTLD_DEFAULT: *mut c_void = usize::MAX as *mut c_void;
#[cfg(all(target_os = "android", target_pointer_width = "32"))]
const RTLD_NOW: i32 = 0;
#[cfg(not(all(target_os = "android", target_pointer_width = "32")))]
#[cfg(not(windows))]
const RTLD_DEFAULT: *mut c_void = ptr::null_mut();
#[cfg(all(target_os = "android", target_pointer_width = "64"))]
const RTLD_NOW: i32 = 2;

unsafe fn find_engine(name: &[u8]) -> *mut c_void {
    debug_assert_eq!(name.last(), Some(&0));
    #[cfg(windows)]
    {
        GetProcAddress(GetModuleHandleW(ptr::null()), name.as_ptr().cast())
    }
    #[cfg(not(windows))]
    {
        let found = dlsym(RTLD_DEFAULT, name.as_ptr().cast());
        #[cfg(target_os = "android")]
        if found.is_null() {
            // RTLD_NOLOAD = 4 on both Android ARM targets.
            let engine = dlopen(b"libswordigo.so\0".as_ptr().cast(), RTLD_NOW | 4);
            if !engine.is_null() {
                let found = dlsym(engine, name.as_ptr().cast());
                dlclose(engine);
                return found;
            }
        }
        found
    }
}

unsafe fn find_exact_tick() -> *mut c_void {
    #[cfg(windows)]
    {
        type Exact = unsafe extern "C" fn(*const c_char, u32) -> *mut c_void;
        let addr = find_engine(b"recaver_resolve_native_exact_v1\0");
        if addr.is_null() {
            return ptr::null_mut();
        }
        let resolve: Exact = std::mem::transmute(addr);
        resolve(
            b"?Tick@ModLoader@Mod@Caver@@QEAAXMPEAVGameViewController@3@@Z\0".as_ptr().cast(),
            1, // REC_NATIVE_CODE
        )
    }
    #[cfg(not(windows))]
    {
        find_engine(b"_ZN5Caver3Mod9ModLoader4TickEfPNS_18GameViewControllerE\0")
    }
}

extern "C" fn detour_tick(this_ptr: *mut c_void, dt: f32, view_controller: *mut c_void) {
    let n = TICK_COUNT.fetch_add(1, Ordering::Relaxed) + 1;
    if n % 600 == 1 {
        // Ignore logging errors; do not unwind across the C boundary.
        use std::io::Write;
        let _ = writeln!(std::io::stderr(), "[HelloReCaver-Rust] Tick #{n} (dt={dt:.4})");
    }
    let orig = ORIG_TICK.load(Ordering::Acquire);
    if !orig.is_null() {
        let original: Tick = unsafe { std::mem::transmute(orig) };
        unsafe { original(this_ptr, dt, view_controller) };
    }
}

#[no_mangle]
pub extern "C" fn recaver_mod_init() {
    if !TICK_HOOK.load(Ordering::Acquire).is_null() {
        return;
    }
    unsafe {
        let install_addr = find_engine(b"ProHook\0");
        let delete_addr = find_engine(b"ProHookDelete\0");
        let target = find_exact_tick();
        if install_addr.is_null() || delete_addr.is_null() || target.is_null() {
            return; // Optional feature: no exact hook API/target.
        }
        let install: Install = std::mem::transmute(install_addr);
        let delete: Delete = std::mem::transmute(delete_addr);
        let mut orig = ptr::null_mut();
        let hook = install(target, detour_tick as *mut c_void, &mut orig);
        if hook.is_null() || orig.is_null() {
            if !hook.is_null() {
                delete(hook);
            }
            return;
        }
        // Managed game-thread initialization and cleanup, not arbitrary
        // concurrent hooking. Prefer engine events for ordinary frame work.
        ORIG_TICK.store(orig, Ordering::Release);
        DELETE_HOOK.store(delete_addr, Ordering::Release);
        TICK_HOOK.store(hook, Ordering::Release);
        TICK_COUNT.store(0, Ordering::Relaxed);
    }
}

#[no_mangle]
pub extern "C" fn recaver_mod_shutdown() {
    let hook = TICK_HOOK.swap(ptr::null_mut(), Ordering::AcqRel);
    let delete = DELETE_HOOK.swap(ptr::null_mut(), Ordering::AcqRel);
    if !hook.is_null() && !delete.is_null() {
        let remove: Delete = unsafe { std::mem::transmute(delete) };
        unsafe { remove(hook) };
    }
    ORIG_TICK.store(ptr::null_mut(), Ordering::Release);
}
