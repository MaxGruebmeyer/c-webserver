use std::ffi::CStr;
use std::os::raw::c_char;

use std::collections::HashMap;

// GENERIC_ERR is not yet used, but here as a potential placeholder in the future
#[allow(dead_code)]
const GENERIC_ERR: i32 = -1;
#[warn(dead_code)]

const OK: i32 = 0;
const INVALID_STR_ERR: i32 = -2;
const INV_HTTP: i32 = -3;
const NO_HEADER_BODY: i32 = -4;
const NO_BODY: i32 = -5;
const METHOD_NOT_SUPPORTED: i32 = -6;

#[derive(PartialEq, Eq)]
enum HttpMethod {
    UNKNOWN = 0,
    GET = 1,
    HEAD = 2,
    POST = 3,
    PATCH = 4,
    DELETE = 5,
}

enum EitherOr<T1, T2> {
    Left(T1),
    Right(T2)
}

// Tell compiler to not mangle the name of this function
#[unsafe(no_mangle)]
pub extern "C" fn call_from_c(bufptr: *const c_char, _buflen: u32) -> i32 {
    // TODO (GM): Do we actually need buflen? What about null termination of string?
    let buf_cstr = unsafe { CStr::from_ptr(bufptr) };
    let buf = match buf_cstr.to_str() {
        Ok(s) => s,
        Err(_) => return INVALID_STR_ERR,
    };

    let (main_header, header) = match get_http_comp(buf) {
        EitherOr::Left(code) => return code,
        EitherOr::Right((x, y)) => (x, y),
    };

    let (method, _path, _version) = match get_mainheader_comp(main_header) {
        EitherOr::Left(code) => return code,
        EitherOr::Right((x, y, z)) => (x, y, z),
    };

    let http_method = match get_http_method(method) {
        HttpMethod::UNKNOWN => return METHOD_NOT_SUPPORTED,
        x => x,
    };

    // Only support GET and HEAD for now
    if http_method != HttpMethod::GET && http_method != HttpMethod::HEAD {
        return METHOD_NOT_SUPPORTED;
    }

    let headers_map: HashMap<&str, &str> = match header.split("\n")
        .filter(|&x| !x.trim().is_empty())
        .map(|x| x.split_once(": ").ok_or(INV_HTTP))
        .collect::<Result<HashMap<_, _>, _>>() {
            Ok(x) => x,
            Err(x) => return x,
    };

    for (k, v) in headers_map {
        println!("{k} -- {v}");
    }

    OK
}

fn get_http_comp(buf: &str) -> EitherOr<i32, (&str, &str)> {
    let header_body: Vec<_> = buf.split("\n\n")
        .filter(|&x| !x.trim().is_empty())
        .collect();

    if header_body.len() > 2 {
        return EitherOr::Left(INV_HTTP);
    } else if header_body.len() == 0 {
        return EitherOr::Left(NO_HEADER_BODY);
    }

    println!("header_body length was {}", header_body.len());

    let header = match header_body.first() {
        None => return EitherOr::Left(NO_HEADER_BODY),
        Some(x) => x,
    };

    // TODO (GM): Of course this only works if header_body.len() == 2
    // TODO (GM): What do we actually need the body for?
    let _body = match header_body.last() {
        None => return EitherOr::Left(NO_BODY),
        Some(x) => x,
    };

    let (main_header, header) = match header.split_once("\n") {
        Some((x, y)) => (x, y),
        None => return EitherOr::Left(INV_HTTP),
    };

    EitherOr::Right((main_header, header))
}

fn get_mainheader_comp(main_header: &str) -> EitherOr<i32, (&str, &str, &str)> {
    let (method, path, version) = match main_header.split_once(" ") {
        None => return EitherOr::Left(INV_HTTP),
        Some((x, y)) => {
            let (a, b) = match y.split_once(" ") {
                None => return EitherOr::Left(INV_HTTP),
                Some((a, b)) => (a, b),
            };

            (x, a, b)
        }
    };

    EitherOr::Right((method, path, version))
}

fn get_http_method(method: &str) -> HttpMethod {
    match method {
        "GET" => HttpMethod::GET,
        "HEAD" => HttpMethod::HEAD,
        "POST" => HttpMethod::POST,
        "PATCH" => HttpMethod::PATCH,
        "DELETE" => HttpMethod::DELETE,
        _ => HttpMethod::UNKNOWN,
    }
}
