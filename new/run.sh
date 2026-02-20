#!/bin/bash
dir=$(dirname ${BASH_SOURCE[0]})
LD_LIBRARY_PATH="${dir}/ext/target/release" "${dir}/a.out"
