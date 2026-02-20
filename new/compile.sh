#!/bin/bash
dir=$(dirname ${BASH_SOURCE[0]})
old_dir=$(pwd)

cd $dir

cd ext
cargo build --release
cd ..

gcc main.c -L ext/target/release/ -lext -o a.out
cd $old_dir
