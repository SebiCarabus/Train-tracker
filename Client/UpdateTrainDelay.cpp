#include "UpdateTrainDelay.h"
Command* UpdateTrainDelay::clone()const{
    Command* rez=new UpdateTrainDelay();
    return rez;
}
string UpdateTrainDelay::get_name()const{
    string rez="update_train_delay";
    return rez;
}
string UpdateTrainDelay::get_arguments(){
  string msg="";
  bool first=true;
  while(msg.empty()){
    if (first==false){
        cout<<"Error: The train ID cannot be an empty string"<<endl;
    }
    if(first==true){
        first=false;
    }
    cout<<"Train ID: ";
    getline(cin,msg);
    trim_spaces(msg);
  }
  string train_id="train_id";
  queue<pair<string,string>>args;
  args.push(make_pair(train_id,msg));
  msg=""; first=true;
  while(msg.empty()){
    if (first==false){
        cout<<"Error: This is not a valid number of minutes"<<endl;
    }
    if(first==true){
        first=false;
    }
    cout<<"How many minutes is gonna be the delay: ";
    getline(cin,msg);
    trim_spaces(msg);
    if(atoi(msg.c_str())<=0){
        msg="";
    }
  }
  string nr_minutes="nr_minutes";
  args.push(make_pair(nr_minutes,msg));
  msg=JSON_templater(this->get_name(),args);
  return msg;
}
void UpdateTrainDelay::exec(int sd,string msg){
  int n=msg.length();
  if(n>=2048){
    cout<<"Error: The provided arguments exceed the capacity of the TCP stream"<<endl;
    return;
  }
  if(write(sd, msg.c_str(), n) != n){
      perror("[Client]Erorr at write()");
      return;
  }
  this->get_server_response(sd);
}