#include "Command.h"
void Command::get_server_response(int sd){
    /*char response[2048];
    int nr_citire;
    while((nr_citire=read(sd,response,sizeof(response)-1))!=0){
        if(nr_citire<0){
            perror("[Client]: Error at read()\n");
            return;
        }
        response[nr_citire]='\0';
        if(response[nr_citire-1]=='~')
        {
            response[nr_citire-1]='\0';
            cout<<response<<endl;
            break;
        }
        cout<<response;
    }*/
   cout<<endl;
   char ch;
   unsigned int nr=0;
   int cod_citire;
   while((cod_citire=read(sd,&ch,sizeof(char)))!=0){
    if(cod_citire<0){
        perror("[Client]: Error at read()\n");
        return;
    }
    if(ch=='~'){break;}
    nr=nr*10+(ch-'0');
   }
   char response[2048];
   unsigned int cur=0;
   while((cod_citire=read(sd,response,sizeof(response)-1))!=0){
    if(cod_citire<0){
        perror("[Client]: Error at read()\n");
        return;
    }
    response[cod_citire]='\0';
    cur+=cod_citire;
    cout<<response;
    if(cur==nr){break;}
   }
   cout<<endl<<endl;
}
int Command::syntax_check(string buffer){
    string name=this->get_name();
    if(buffer==name){
        return 0;
    } else {
        to_ascii_lower(buffer);
        if (buffer==name){
            return 1;
        }
    }
    return -1;
}