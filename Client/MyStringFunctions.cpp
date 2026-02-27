#include "MyStringFunctions.h"
void remove_spaces(string &buffer){
    int i=0,j=0;
    while(i<buffer.length()){
        if (buffer[i]!=' '&&buffer[i]!='\t'){
            buffer[j++]=buffer[i];
        }
        i++;
    }
    buffer.resize(j);
}
void remove_first_spaces(string &buffer){
    while(!buffer.empty() && (buffer[0]==' ' || buffer[0]=='\t')){
        buffer=buffer.substr(1);
    }
}
void remove_last_spaces(string &buffer){
    while(!buffer.empty() && isspace(buffer.back())){
        buffer.pop_back();
    }
}
void trim_spaces(string &buffer){
    remove_first_spaces(buffer);
    remove_last_spaces(buffer);
}
void to_ascii_lower(string &buffer){
    for(int i=0;i<buffer.length();i++)
    {
        char ch=buffer[i];
        if ('A'<=ch&&ch<'Z'){
            ch+=32;
        }
        buffer[i]=ch;
    }
}
void read_command(string &buffer){
    buffer="";
    getline(cin,buffer);
    trim_spaces(buffer);
}
string JSON_templater(string name,queue<pair<string,string>>args){
    string rez="{\"command\":\""+name+"\"";
    while(!args.empty()){
        rez+=",";
        pair<string,string>arg=args.front();
        string arg_name=arg.first;
        string arg_val=arg.second;
        rez+="\""+arg_name+"\":"+"\""+arg_val+"\"";
        args.pop();
    }
    rez+="}";
    return rez;
}
