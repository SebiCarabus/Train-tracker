#include "GetDepartures.h"
Command* GetDepartures::clone()const{
    Command* rez=new GetDepartures();
    return rez;
}
string GetDepartures::get_name()const{
    string rez="get_departures";
    return rez;
}
string GetDepartures::get_arguments(){
  string msg="";
  bool first=true;
  while(msg.empty()){
    if (first==false){
        cout<<"Error: The station's name cannot be an empty string"<<endl;
    }
    if(first==true){
        first=false;
    }
    cout<<"Station's name: ";
    getline(cin,msg);
    trim_spaces(msg);
  }
  string station="station";
  queue<pair<string,string>>args;
  args.push(make_pair(station,msg));
  msg=JSON_templater(this->get_name(),args);
  return msg;
}
void GetDepartures::exec(int sd,string msg){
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