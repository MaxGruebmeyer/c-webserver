use std::ffi::CStr;
use std::os::raw::c_char;

// GENERIC_ERR is not yet used, but here as a potential placeholder in the future
#[allow(dead_code)]
const GENERIC_ERR: i32 = -1;
#[warn(dead_code)]

const INVALID_STR_ERR: i32 = -2;
const OK: i32 = 0;

// Tell compiler to not mangle the name of this function
#[unsafe(no_mangle)]
pub extern "C" fn call_from_c(bufptr: *const c_char, buflen: u32) -> i32 {
    let buf_cstr = unsafe { CStr::from_ptr(bufptr) };
    let buf = match buf_cstr.to_str() {
        Ok(s) => s,
        Err(_) => return INVALID_STR_ERR,
    };

    println!("You just called a Rust function from C!");
    println!("Received a buffer of len {buflen} from C, it's content is:\n{buf}\n");

    OK
}
