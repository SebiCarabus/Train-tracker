#include "GetTrainIds.h"
Command* GetTrainIds::clone()const{
    Command* rez=new GetTrainIds();
    return rez;
}
string GetTrainIds::get_name()const{
    string rez="get_train_ids";
    return rez;
}
string GetTrainIds::get_arguments(){
    string msg="";
    queue<pair<string,string>>args;
    msg=JSON_templater(this->get_name(),args);
    return msg;
}
void GetTrainIds::exec(int sd,string msg){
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