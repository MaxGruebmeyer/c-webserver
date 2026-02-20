// Tell compiler to not mangle the name of this function
#[unsafe(no_mangle)]
pub extern "C" fn call_from_c() {
    println!("You just called a Rust function from C!");
}
