// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Xcalibre — Full license: https://www.gnu.org/licenses/gpl-3.0.html#license-text
#include <iostream>
#include <cstdio>
#include <vector>
#include <cstdint>
#include <sys/stat.h>

typedef int32_t i32;
typedef uint32_t u32;

#define TOKEN_NAME 0
#define TOKEN_WHITESPACE 1
#define TOKEN_OTHER 2
#define TOKEN_STRING 3
#define TOKEN_COMMENT 4

#define TOKEN_DELETED 5
#define TOKEN_INSERTED 6

float version=0.1;

unsigned int outputLineLimit=10;

bool c_or_cpp=0;

bool traceDirectiveFound=0;

const std::string manual=R"TRACE_MANUAL(
Trace (Created by Xcalibre)






:::::: Purpose ::::::
This program is for debugging C and C++ code with gcc, g++, clang, or TinyC.
As it walks through a specific block of code it displays the exact line being executed.
You can also display variable values and execute functions along every step allowing you
to customize Trace's output on the fly.



:::::: What it does ::::::
Trace loads your given source files into memory
and embeds its code into them whenever the specific tokens
are found, which leads to the compiled program having the debugger 
basically embedded within it. This way you get full visual representation
of the lines, plus optionally what your variable values are depending on
how you set it up. 




:::::: How to use it ::::::
Wherever you put your compilation command, you just put trace at the beginning.
For example: "gcc main.c -o program" > "trace gcc main.c -o program".

Now in your code you use TRACE_DEBUGGER_BEGIN and TRACE_DEBUGGER_END, 
wrap those two around any section of your code.

After your program compiles you execute it, and once execution gets to TRACE_DEBUGGER_BEGIN
it will show the exact line being executed, plus --linecount lines before it, by default the
line count is 10.

If you want to see the output of variables along the way you can use: TRACE_DEBUGGER_SETFUNCTION: MyFunction(myArgs...)
and it will execute that function along every step of the way, which you can use to print the values of variables.
This function will change when it exits the current scope, as the variables you are referencing may no longer
be in scope after scope descends via '}'.

-NOTE: With each step you hit Enter to advance forward.

Continue onward for a full example.





:::::: Show and tell ::::::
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






:::::: Bugs ::::::
Please report bugs at my github (I think you can do that, not sure) 
or contact me personally on Telegram @xcalibre_3.

I thought there would be a bug with switch/case statements but upon testing it somehow
functioned normally, I do not understand why just yet, maybe errors don't occur there like
I thought they would, if you have any trouble with those particular statements you know 
where to find me.

*One known bug: Apparently trace and makefiles do not like each other.
Or maybe it's multifile projects, I'm still testing to figure out it.

-If you're reading this line right now, you're using the very first release of Trace.
-Trace has a bit to evolve before it is a mature software.






:::::: License ::::::
GPL 3.0, long live software communism.





:::::: Parameters ::::::
--linecount <n> "trace --linecount 20 g++ main.cpp -o program"  tells it how many lines 
of your code to display as it walks through.

--license shows the associated license.

--version shows the version of Trace.

--help shows this manual.
)TRACE_MANUAL";

const std::string TRACE_PART1=R"TRACE(
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
#endif
)TRACE";

const std::string TRACE_PART2=R"TRACE(
#include <stdio.h>
#include <stdlib.h>

#define TRACE_DEBUGGER_OUTPUT_LINE_LIMIT )TRACE";

const std::string TRACE_PART3=R"TRACE(


#define TRACE_DEBUGGER_OUTPUT(ln, iter, fn) do{printf("\033[2J\033[H"); fn; TRACE_DEBUGGER_LINE_OUTPUT(ln, iter); TRACE_DEBUGGER_PAUSE_TERMINAL(); }while(0)



void TRACE_DEBUGGER_LINE_OUTPUT(const char**  ln, unsigned int iter){

	for(int i=(int)(iter)-TRACE_DEBUGGER_OUTPUT_LINE_LIMIT; i<=(int)iter; i++){

		if(i>-1 && i<iter)
		printf("%s\n", ln[i]);

		else if(i==iter)
		printf("\033[42;30m>%s\033[0m\n", ln[i]);

	}
	
}


void TRACE_DEBUGGER_PAUSE_TERMINAL(){
FILE* tty=NULL;

fflush(stdout);
tty=fopen("/dev/tty", "r");

	if(tty!=NULL){
	int ch;
		while((ch=fgetc(tty))!='\n' && ch!=EOF){}
	fclose(tty);
	} 

    else{
	int ch;
		while((ch=getchar())!='\n' && ch!=EOF){}
	}
    
}

#undef NULL

#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic pop
#endif
)TRACE";



struct TOKEN{
i32 type;
u32 line;
std::string value;
std::string filename;
};


struct SOURCEFILE{
std::vector<TOKEN> tokens;
std::string filename;
};


std::string readfile(const char* fname){
std::string data;
FILE* file=fopen(fname, "rb");

	if(file!=NULL){
	struct stat st;
	
	    if(stat(fname, &st)==0){
		char buffer[st.st_size+1];
		buffer[fread(buffer, 1, st.st_size, file)]='\0';
		data=buffer;
		fclose(file);
		}
		
	}
	
return data;
}


bool getextension(std::string filename, std::string& out){
u32 i=filename.length()-1, j;
bool hasExtension=0;

	while(i>0){

		if(filename[i]=='.'){
		hasExtension=1;
		j=i;
		i=0;
		}

		else
		i--;
		
	}


	if(hasExtension){
	
		for(i=j; i<filename.length(); i++)
		out+=filename[i];
		
	}

	if(out.length()>0)
	return 1;
	
return 0;
}



int getTokenType(char ch){

	if((ch>=48 && ch<=57) || 
		(ch>=65 && ch<=90) ||
		(ch>=97 && ch<=122) || ch=='_'){
	return 0;
	}

	else if(ch=='\r' || ch=='\n' || ch=='\t' || ch==' '){
	return 1;
	}

return 2;
}



void clearToken(TOKEN* t){
t->value="";
t->type=-1;
}



bool compareToken(const TOKEN& token, i32 type, const char* value){

	if(token.type==type && token.value==value)
	return 1;

return 0;
}



void getStringTokens(std::string data, std::vector<TOKEN>* tokens){
TOKEN token;
u32 line=1;

	for(i32 i=0; i<(i32)data.length(); i++){
	token.line=line;

		switch(getTokenType(data[i])){

			//name tokens
			case 0:{

				if(token.type!=0)
				clearToken(&token);

			token.type=TOKEN_NAME;
			token.value+=data[i];
			}break;

			//white space tokens
			case 1:{

				if(token.type==0){
				tokens->push_back(token);
				clearToken(&token);
				}
				
			token.type=TOKEN_WHITESPACE;
			token.value=data[i];
			tokens->push_back(token);

				if(data[i]=='\n')
				line++;
		
			}break;

			//other tokens, comments, and strings
			case 2:{

				if(token.type==0){
				tokens->push_back(token);
				clearToken(&token);
				}

				//double-quote string literals
				if(data[i]=='"'){
				bool cont=1;

				clearToken(&token);
				i++;
				token.value+="\"";
				
					while(i<(i32)data.length() && cont){

						if(data[i]=='"'){

							if(i-1>-1 && data[i-1]=='\\'){

								if(i-2>-1 && data[i-2]=='\\')
								cont=0;
					
							}

							else
							cont=0;
							
						}

						else
						token.value+=data[i];

					i++;
					}

				i--;
				token.value+="\"";
				token.type=TOKEN_STRING;
				}

				//single-quote string literals
				else if(data[i]=='\''){
				bool cont=1;

				clearToken(&token);
				i++;

				token.value="'";
				
					while(i<(i32)data.length() && cont){

						if(data[i]=='\''){

							if(i-1>-1 && data[i-1]=='\\'){

								if(i-2>-1 && data[i-2]=='\\')
								cont=0;
	
							}	

							else
							cont=0;
							
						}

						else
						token.value+=data[i];

					i++;
					}

				i--;
				token.value+="'";
				token.type=TOKEN_STRING;
				}				
				
				//multiline comments
				else if(i+1<(i32)data.length() && data[i]=='/' && data[i+1]=='*'){
				bool cont=1;

				i+=2;
				clearToken(&token);
				token.value="/*";
				
					while(i+1<(i32)data.length() && cont){

						if(data[i]=='*' && data[i+1]=='/')
						cont=0;

						else if(data[i]=='\n'){
						token.value+=data[i];
						line++;
						}

						else
						token.value+=data[i];

					i++;
					}

				token.value+="*/";
				token.type=TOKEN_COMMENT;
				}

				//single line comments
				else if(i+1<(i32)data.length() && data[i]=='/' && data[i+1]=='/'){
				bool cont=1;

				clearToken(&token);
				token.value+=data[i];
				token.value+=data[i+1];
				i+=2;

					while(i<(i32)data.length() && cont){

						if(data[i]=='\n'){
						token.value+=data[i];
						cont=0;
						}

						else
						token.value+=data[i];
						
					i++;
					}

				i-=1;
				token.type=TOKEN_COMMENT;
				}

				else{
				token.type=TOKEN_OTHER;
				token.value=data[i];
				}
				
			tokens->push_back(token);
			}break;

		}

	}

	if(token.type==0)
	tokens->push_back(token);
	
}




std::string escapeString(std::string str){
std::string out;

	for(u32 i=0; i<str.length(); i++){

		if(str[i]=='\\')
		out+="\\\\";

		else if(str[i]=='"')
		out+="\\\"";

		else
		out+=str[i];
		
	}

return out;
}





void traceDebuggerBegin(SOURCEFILE& file, u32 pos){
std::vector<TOKEN>& tokens=file.tokens;
std::vector<std::string> lines, functions;
u32 beginPos=pos, lineIterator=0;
std::string func=" ", lineCollector;
bool collectFunction=0;

tokens[pos].value="";
tokens[pos].type=TOKEN_DELETED;
functions.push_back(" ");

	while(tokens[pos].value!="TRACE_DEBUGGER_END"){
	u32 linePos=tokens[pos].line;
	bool collectSetFunction=0;
	TOKEN lineToken;
	std::string lineCollector=std::to_string(linePos)+":";
	
		while(tokens[pos].value!="\n"){

			if(tokens[pos].value=="TRACE_DEBUGGER_SETFUNCTION"){

				while(tokens[pos].value!=":"){
				tokens[pos].type=TOKEN_DELETED;
				pos++;
				}

			tokens[pos].type=TOKEN_DELETED;
			collectFunction=1;
			}

			else if(collectFunction){
			func="";
				
				while(tokens[pos].value!="\n"){
				func+=tokens[pos].value;
				tokens[pos].type=TOKEN_DELETED;
				pos++;
				}

			pos--;
			functions[functions.size()-1]=func;
			collectFunction=0;						
			}
			
			else{

				if(tokens[pos].value=="{"){

					if(functions.size()>0)
					functions.push_back(functions[functions.size()-1]);

					else
					functions.push_back(" ");
					
				}

				if(tokens[pos].value=="}"){

					if(functions.size()==0)
					functions.push_back(" ");

					else
					functions.pop_back();
					
				}
				
			lineCollector+=tokens[pos].value;
			}
			
		pos++;
		}

	lineToken.type=TOKEN_INSERTED;
	lineToken.value="TRACE_DEBUGGER_OUTPUT(TRACE_DEBUG_LINE_STRING_LIST, "+
	std::to_string(lineIterator)+", ";

		if(functions.size()>0)
		lineToken.value+=functions[functions.size()-1];

		else
		lineToken.value+=" ";

	lineToken.value+=");";
	tokens.insert(tokens.begin()+pos, lineToken);
	lines.push_back(lineCollector);
	lineIterator++;
	pos+=2;
	}

tokens[pos].type=TOKEN_INSERTED;
tokens[pos].value="free(TRACE_DEBUG_LINE_STRING_LIST);\n";
tokens[beginPos].type=TOKEN_INSERTED;
tokens[beginPos].value="const char** TRACE_DEBUG_LINE_STRING_LIST;\n";
tokens[beginPos].value+="TRACE_DEBUG_LINE_STRING_LIST=(const char**)malloc(sizeof(char*)*"+std::to_string(lines.size())+");\n";

	for(u32 i=0; i<lines.size(); i++)
	tokens[beginPos].value+="TRACE_DEBUG_LINE_STRING_LIST["+std::to_string(i)+"]=\""+escapeString(lines[i])+"\";\n";

}




bool modifySourceCode(std::vector<SOURCEFILE>& files){

	for(u32 i=0; i<files.size(); i++){
	SOURCEFILE& file=files[i];	

		for(u32 j=0; j<file.tokens.size(); j++){

			if(file.tokens[j].type==TOKEN_DELETED)
			continue;

			if(compareToken(file.tokens[j], TOKEN_NAME, "TRACE_DEBUGGER_BEGIN")){
			traceDirectiveFound=1;
			traceDebuggerBegin(file, j);
			}

		}
	
	}

return 0;
}




void arrangeSourceCode(std::vector<SOURCEFILE>& files, std::string& code){

	if(traceDirectiveFound){
	code+=TRACE_PART1;

		if(!c_or_cpp)
		code+="#ifndef NULL\n#define NULL (void*)0\n#endif\n";

		else
		code+="#ifndef NULL\n#define NULL nullptr\n#endif\n";
	
	code+=TRACE_PART2;
	code+=std::to_string(outputLineLimit);
	code+=TRACE_PART3;
	}

	for(u32 i=0; i<files.size(); i++){
	code+="\n#line 1 \""+files[i].filename+"\"\n";

		for(u32 j=0; j<files[i].tokens.size(); j++){

			if(files[i].tokens[j].type!=TOKEN_DELETED)
			code+=files[i].tokens[j].value;
		}
		
	}

}





int main(int argc, char* argv[]){
FILE* file=nullptr; 
std::string cmd, code;
std::vector<SOURCEFILE> files;
bool compilerFound=0;

	for(int i=1; i<argc; i++){
	std::string arg=argv[i];

		if(arg[0]!='-'){
		std::string ext;

			//Process TRACE args 
			if(!compilerFound){

				if(arg=="g++"){
				c_or_cpp=1;
				cmd+=arg+" -x c++ - ";
				}
				
				else if(arg=="clang++"){
				c_or_cpp=1;
				cmd+=arg+" -x c++ - ";
				}

				else{
				c_or_cpp=0;
				cmd+=arg+" -x c - ";
				}
	
			compilerFound=1;
			continue;
			}

			//Tokenize source code
			else if(getextension(arg, ext) && (ext==".cpp" || ext==".c")){
			SOURCEFILE src;
			getStringTokens(readfile(arg.c_str()), &src.tokens);
			src.filename=arg;
			files.push_back(src);
			}

			//Process compiler args
			else{
			cmd+=arg+" ";
			}
			
		}

		else{

			//Process compiler flags
			if(compilerFound){
			cmd+=arg+" ";
			}

			//Process CCT flags
			else{

				if(arg=="--linecount"){
				outputLineLimit=std::stoi(argv[i+1]);
				i++;
				}

				else if(arg=="--version"){
				std::cout<<version<<std::endl;
				return 0;
				}

				else if(arg=="--license"){
				std::cout<<"GPL v3.0 or later\nIf you use this software as a compiled binary on a project then neither you nor the project will be bound to its license.\n"<<
				"All legal obligations only apply to use of Trace's source code."<<std::endl;
				return 0;
				}

				else if(arg=="--help"){
				std::cout<<manual<<std::endl;
				return 0;
				}
			
			}

		}
		
	}

modifySourceCode(files);
arrangeSourceCode(files, code);

//If you want to uncomment this line and comment the lines below it
//you will see the code generated to make Trace work.
//std::cout<<"CODE: "<<std::endl<<code<<std::endl;

file=popen(cmd.c_str(), "w");

	if(file){	
	fwrite(code.c_str(), sizeof(char), code.size(), file);
	pclose(file);
	}

return 0;
}
