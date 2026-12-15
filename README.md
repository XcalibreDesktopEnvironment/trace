# Trace
Super versatile debugging software for C and C++ if you're using gcc, g++, clang, or TinyC.

It shows you line by line from your own code what's being executed and from your own code you can easily create your own variable watching functions,
you can switch between different user-defined functions at any point, it only debugs when and where you tell it to.
It does not need debugging symbols, you can compile a completely stripped down binary and this will work the same way.
It's super light weight and easy to use, doesn't require any external dependencies or anything, if you can compile your project it'll work.

----------------------------------------------
-See the bug report at the end of this README.
----------------------------------------------

To use it you just place it in the back of your compilation commands like so:

turn:
```
gcc main.c -o program
```
into:
```
trace gcc main.c -o program
```
...and then you just add a few lines to your code where you want to do your debugging.

Let's take a basic C program:
```c
#include <stdio.h>

void main(){
char hello[]="Hello world!";

	for(int i=0; i<12; i++){

		if(hello[i]=='w'){
		hello[i]='W';
		}
		
	printf("%c", hello[i]);
	}

}
```

If you turn it into this:
```c
#include <stdio.h>

void helloWatcher(char* hello, int i){
printf("POSITION: %c\n", hello[i]);
}

void main(){
char hello[]="Hello world!";

TRACE_DEBUGGER_BEGIN
	for(int i=0; i<12; i++){
	TRACE_DEBUGGER_SETFUNCTION: helloWatcher(hello, i)

		if(hello[i]=='w'){
		hello[i]='W';
		}
		
	printf("%c", hello[i]);
	}
TRACE_DEBUGGER_END
}
```
- (Note the colon after TRACE_DEBUGGER_SETFUNCTION, that's not a typo, I know these look like they're supposed to be macros but they are Trace directives, no need to add semicolons at the end)

Then once you compile and execute the program, if it makes it to the point you're focussing the debugging on it will step through each frame like an animation every time you press Enter:

```
>12:

POSITION: H
12:
>13:    for(int i=0; i<12; i++){
```
```
POSITION: H
12:
13:     for(int i=0; i<12; i++){
>14:
```
```
POSITION: H
12:
13:     for(int i=0; i<12; i++){
14:
15:             if(hello[i]=='w'){
16:             hello[i]='W';
>17:            }
```
Take note how it skips the if statement because its value was 0.
When i==6 then hello[i] will be 'w' and it will walk through the if statement
When it seems to be skipping lines or jumping, this is why that's happening.
Important thing to note is that the output displayed is AFTER the line of code is executed
It is done this way so that you know that what you're seeing is what you got.
```	
POSITION: H
12:
13:     for(int i=0; i<12; i++){
14:
15:             if(hello[i]=='w'){
16:             hello[i]='W';
17:             }
>18:
```
```
POSITION: H
12:
13:     for(int i=0; i<12; i++){
14:
15:             if(hello[i]=='w'){
16:             hello[i]='W';
17:             }
18:
>19:    printf("%c", hello[i]);
```
```
POSITION: e
12:
>13:    for(int i=0; i<12; i++){
```
all the way to...
```
POSITION: !
12:
13:     for(int i=0; i<12; i++){
14:
15:             if(hello[i]=='w'){
16:             hello[i]='W';
17:             }
18:
>19:    printf("%c", hello[i]);
```

## BUG FOUND ON Sat Dec:12 3.34PM
For now it does not work with GUI apps, and it does not work with multiple source files in a project, I'll have to fix this at some point.
It's not actually fit to be used in a serious way currently.
I should have tested this more before uploading, this marks a failure on my part because I wanted it to be a one-day project, which it was.
I spent exactly one day on this, I'll get to fixing it some day but for now I'm working on too many other things atm.

--------------------------------------------------------------------------------------------------------------------------------------------

Trace takes scoping into account so after every block it either falls back to a previously assigned function or no function at all.
TRACE_DEBUGGER_SETFUNCTION can be used anywhere and as many times as you want between TRACE_DEBUGGER_BEGIN and TRACE_DEBUGGER_END.
This allows you to watch variables that are only in scope at certain points in your code.

Just a heads up though, whether or not you end up loving it, your linter's definitely going to hate it, ignore the error flags that will show up with linters, it will compile because
Trace embeds itself into your code and compiles it using the given compiler, so it will replace those lines with valid C code which executes during runtime.

## INSTALLATION:
```
sudo make install
```

