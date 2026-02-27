#include "GetTrainSchedule.h"
Command* GetTrainSchedule::clone()const{
    Command* rez=new GetTrainSchedule();
    return rez;
}
string GetTrainSchedule::get_name()const{
    string rez="get_train_schedule";
    return rez;
}
string GetTrainSchedule::get_arguments(){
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
  msg=JSON_templater(this->get_name(),args);
  return msg;
}
void GetTrainSchedule::exec(int sd,string msg){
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