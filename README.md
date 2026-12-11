# trace
Super versatile debugging software for C and C++ if you're using gcc, g++, clang, or TinyC.

It shows you line by line from your own code what's being executed and from your own code you can easily create your own variable watching functions,
you can switch between different user-defined functions at any point, it only debugs when and where you tell it to.

::EXAMPLE::

So let's take a basic C program:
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

If you turn it into this:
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

	-then you'll see a series of frames as it walks through your code after you compile and execute the program:
  
>12:

POSITION: H
12:
>13:    for(int i=0; i<12; i++){

POSITION: H
12:
13:     for(int i=0; i<12; i++){
>14:

POSITION: H
12:
13:     for(int i=0; i<12; i++){
14:
15:             if(hello[i]=='w'){
16:             hello[i]='W';
>17:            }

	-Take note how it skips the if statement because its value was 0.
	-When i==6 then hello[i] will be 'w' and it will walk through the if statement
	-When it seems to be skipping lines or jumping, this is why that's happening.
	-Important thing to note is that the output displayed is AFTER the line of code is executed
	-It is done this way so that you know that what you're seeing is what you got.
	
POSITION: H
12:
13:     for(int i=0; i<12; i++){
14:
15:             if(hello[i]=='w'){
16:             hello[i]='W';
17:             }
>18:

POSITION: H
12:
13:     for(int i=0; i<12; i++){
14:
15:             if(hello[i]=='w'){
16:             hello[i]='W';
17:             }
18:
>19:    printf("%c", hello[i]);

POSITION: e
12:
>13:    for(int i=0; i<12; i++){

	-all the way to...

POSITION: !
12:
13:     for(int i=0; i<12; i++){
14:
15:             if(hello[i]=='w'){
16:             hello[i]='W';
17:             }
18:
>19:    printf("%c", hello[i]);

