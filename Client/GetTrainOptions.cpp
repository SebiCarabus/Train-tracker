#include "GetTrainOptions.h"
Command* GetTrainOptions::clone()const{
    Command* rez=new GetTrainOptions();
    return rez;
}
string GetTrainOptions::get_name()const{
    string rez="get_train_options";
    return rez;
}
string GetTrainOptions::get_arguments(){
  string msg="";
  bool first=true;
  while(msg.empty()){
    if (first==false){
        cout<<"Error: The starting station's name cannot be an empty string"<<endl;
    }
    if(first==true){
        first=false;
    }
    cout<<"Starting station's name: ";
    getline(cin,msg);
    trim_spaces(msg);
  }
  string name_tag="starting_station";
  queue<pair<string,string>>args;
  args.push(make_pair(name_tag,msg));

  msg="";first=true;
  while(msg.empty()){
    if (first==false){
        cout<<"Error: The destination station's name cannot be an empty string"<<endl;
    }
    if(first==true){
        first=false;
    }
    cout<<"Destination station's name: ";
    getline(cin,msg);
    trim_spaces(msg);
  }
  name_tag="final_station";
  args.push(make_pair(name_tag,msg));

  msg=JSON_templater(this->get_name(),args);
  return msg;
}
void GetTrainOptions::exec(int sd,string msg){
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