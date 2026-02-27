#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <string.h>
#include <vector>
#include <iostream>
#include <string>
#include <signal.h>
#include "MyStringFunctions.h"
#include "GetTrainSchedule.h"
#include "GetArrivals.h"
#include "GetDepartures.h"
#include "GetTrainDelay.h"
#include "GetTrainOptions.h"
#include "ReserveSeat.h"
#include "UpdateTrainDelay.h"
#include "Help.h"
#include "Exit.h"
#include "GetTrainIds.h"
#define NR_COMMANDS 10

using namespace std;
extern int errno;
bool syntax_err;
int port;
int sd;
struct sockaddr_in server;
Command* available_commands[NR_COMMANDS];

void sigint_handler(int nr){cout<<endl;close(sd);exit(EXIT_SUCCESS);}
void commands_init(){
    available_commands[0]=new GetTrainSchedule();
    available_commands[1]=new GetArrivals();
    available_commands[2]=new GetDepartures();
    available_commands[3]=new GetTrainDelay();
    available_commands[4]=new GetTrainOptions();
    available_commands[5]=new ReserveSeat();
    available_commands[6]=new UpdateTrainDelay();
    available_commands[7]=new GetTrainIds();
    available_commands[8]=new Help();
    available_commands[9]=new Exit();
}

Command* get_command(string name){
    syntax_err=false;
    for(unsigned i=0;i<NR_COMMANDS;i++){
        int rez=available_commands[i]->syntax_check(name);
        if(rez>=0){
            if(rez==0){
                return available_commands[i]->clone();
            }
            else{
                printf("\nSyntax Error: Maybe you wanted to type \"");
                cout<<available_commands[i]->get_name()<<"\""<<endl<<endl;
                syntax_err=true;
                return nullptr;
            }
        }
    }
    return nullptr;
}

void exec(string buffer,int sd){
    istringstream iss(buffer);
    unsigned nr=0;
    string word;
    string first_word;
    while(iss>>word){
        nr++;
        if(nr==1){
            first_word=word;
        }
    }
    Command *requested_command=get_command(first_word);
    if (requested_command!=nullptr){
        if(nr>1){
            printf("\nSyntax Error: The command \"");
            cout<<requested_command->get_name()<<"\" takes 0 arguments"<<endl<<endl;
            return;
        }
        else{
            //cout<<"Valid comand: "<<requested_command->get_name()<<endl;
            cout<<endl;
            string input=requested_command->get_arguments();
            requested_command->exec(sd,input);
        }
    }
    else{
        if(syntax_err==false){
            cout<<"\nError: The typed command does not exist\n"<<endl;
        }
        
    }
   
}
int main(int argc, char *argv[]){
    commands_init();
    if (argc != 3)
    {
      printf ("Sintaxa: %s <adresa_server> <port>\n", argv[0]);
      return -1;
    }
    port = atoi (argv[2]);
    if ((sd = socket (AF_INET, SOCK_STREAM, 0)) == -1){
      perror ("Eroare la socket().\n");
      return errno;
    }
    signal(SIGINT,sigint_handler);
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = inet_addr(argv[1]);
    server.sin_port = htons (port);
  
    //cout<<"Server socket descriptor: "<<sd<<endl;
    if (connect (sd, (struct sockaddr *) &server,sizeof (struct sockaddr)) == -1){
      perror ("[Client]Eroare la connect().\n");
      return errno;
    }
    available_commands[8]->exec(sd,"");
    //cout<<endl;
    string cl_input;
    while(1){
        cout<<"Input your command: ";
        read_command(cl_input);
        exec(cl_input,sd);
    }
    close(sd);
    return 0;
}
