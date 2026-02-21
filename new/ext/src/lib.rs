use std::ffi::CStr;
use std::os::raw::c_char;

// GENERIC_ERR is not yet used, but here as a potential placeholder in the future
#[allow(dead_code)]
const GENERIC_ERR: i32 = -1;
#[warn(dead_code)]

const OK: i32 = 0;
const INVALID_STR_ERR: i32 = -2;
const INV_HTTP: i32 = -3;
const NO_HEADER_BODY: i32 = -4;
const NO_BODY: i32 = -5;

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

    let header_body: Vec<_> = buf.split("\n\n")
        .filter(|&x| !x.is_empty())
        .collect();

    if header_body.len() > 2 {
        return INV_HTTP;
    } else if header_body.len() == 0 {
        return NO_HEADER_BODY;
    }

    println!("header_body length was {}", header_body.len());

    let header = match header_body.first() {
        None => return NO_HEADER_BODY,
        Some(x) => x,
    };

    // TODO (GM): Of course this only works if header_body.len() == 2
    // TODO (GM): What do we actually need the body for?
    let _body = match header_body.last() {
        None => return NO_BODY,
        Some(x) => x,
    };

    let (main_header, header) = match header.split_once("\n") {
        Some((x, y)) => (x, y),
        None => return INV_HTTP,
    };

    let headers: Vec<_> = header.split("\n")
        .filter(|&x| !x.is_empty())
        .collect();

    println!("Main header: {main_header}\n");

    for h in headers {
        println!("{h}");
    }

    OK
}
