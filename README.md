# C-Webserver

Webserver draft written in C, written for educational purposes. Unfinished,
unpolished, and written during **my first year of my CS undergrad.**
Do not judge my coding ability from this, I have learned a lot since then.
But maybe this project is helpful for someone :)

**It was built without AI, without Google, just from the Linux manpages.**
I wanted to see what software development in the 80s would have felt like.
Is it finished? No. Is it good? No. Did I have a lot of fun? Heck yeah!

## Why, how and the process

This repo contains a rough draft of how a webserver could be implemented in C.
Since C is a pretty barebone language it utilizes a lot of Unix syscalls to
achieve the desired functionality. This of course includes the Socket API, but
also fork syscalls to support multithreading.

This was not built to be the most robust or reliable webserver ever,
it was built because I really wanted to feel like what it would be like
to write a webserver in the 80s or 90s (and learn a lot in the process).
Therefore a lot of solutions here might be suboptimal because the main
reference for me were the Linux manpages instead of Google, ChatGPT & Co.
I never bothered to research (potentially better) alternatives.
The goal of this project was to learn as much as possible and work as close
to the operating systems (meaning without 3rd-party-libs) as possible.
That's why the whole code depends a lot on syscalls and barebones libraries
instead of more advanced 3rd-party-libraries.

The whole project even started with not using syscalls like `accept` explicitly at all,
but instead providing one generic `syscall` function (in inline assembly) that
took a syscall no as a parameter - as I said, curiosity was the main drive
for most of this project. This feature has since been reverted due to
(an obvious) platform dependence.

## How it works

All of the network communication was written via the Socket API.
Multithreading to handle multiple connections was done via `fork` (and not
e.g. `pthreads` due to me wanting to do as much as possible 'manually').
For the moment, routing is just an array. Since there are not a lot of routes
iterating an array works just fine. Obviously this becomes ineffective
for more routes, a BST or a HashMap (perfect hashing?) would be
the more performant choice.

For now it supports the following functionality:
- Handling of basic HTTP GET connections
- Support of basic routing
- Returning of hardcoded HTML
- Support of multiple simultaneous connections

While the following features are still under construction:
- Error page currently returns a 200 OK instead of a 404 NOT FOUND.
- Handling of more than just GET requests (e.g. POST, PUT, PATCH, HEAD, DELETE, ...)
- Allowing query parameters and html bodies
- Return .html files instead of hardcoding HTML in a .c file (basically fs io)
- ... and much more

Currently the routes '/Unix' and '/Matheraum' are defined, as well as the index page.
Everything else should lead to an HTTP 404 Error Page.

## How to run

### Some remarks about supported operating systems

Since this project hugely utilizes the Unix syscalls it will only run on Unix systems.
However, since I've only tested it on Linux x86_64 I don't want to make any guarantees about non-Linux systems.

### Well, how do I run the thing on Linux?

Just use the project's Makefile and run `make` which will create an executable
called `webserver` in the `bin` directory. Running it will create a new instance
listening on `127.0.0.1:8080`.

Of course you can also compile the project manually using a compiler of your choice
(gcc, llvm, ...) and linking all required files (e.g. everything in `src`).

## How to test

Of course you can just open a browser and type `http://localhost:8080`, however
your browser tries to load a lot of stuff (`favicon.ico`, ...) and not just the page itself.
It will work, but there will be some errors/unserved request in the server logs.
If you want a "better" log outpur, just use `curl`.

## TODO

- Implement document generation with e.g. doxygen
- Analyze the program for memory leaks with valgrind (there shouldn't be any, but you never know :P)
- Implement TCP state machine so connection terminates correctly (so we avoid TIME_WAIT)
- Implement unit tests - possibly with Unity
- Add static + dynamic asserts where it makes sense
- Make port configurable via config file and not during compile time!
- Clean up `src` folder, e.g. put header files in a subfolder, group files together etc
- Allow serving of mutliple connections simultaneously (test this via Gatling or similar)
- Support the most basic HTTP/1.1 Features
    - Basic request structure
    - GET/POST/PUT/DEL
- Support HTTPS
- Support keep-alive
- Provide different startup options via configuration file and other maybe during compile time
- Provide basic CI incl. build and build instructions
- Get a domain and host the thing
- Automize deployment via terraform (-> Maybe check how difficult it is to allow deployment to e.g. both AWS and GCP)
- Full HTTP/1.1 Compliance
- Do a security review
    - Watch out for buffer overflows
    - Do we need to support Auth of some sort?
- Use the webserver to host an actual website
- Perftest the shit out of it (& compare with other webservers)

## Writeup of dev process

- Try to do it with barebone tools and built in features
- Use man pages to see what we need to do (e.g. man socket)
- Use assembly to learn how to write a syscall (-> Register size is important!) -> NULL args are also important
- When writing about the dev process go in steps, e.g. building something with all the libraries first and
then removing the libs one after the other until you're left with the C89 stdlibs only)
- "Multithreading" via fork
- How 2 routing -> Array because not a lot of routes -> Performance + Simplicity -> Maybe BST or HashMap later
- Switch to C11 and standard libraries, e.g. <unistd.h>, <netinet/in.h>, ...
