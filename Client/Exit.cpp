#include "Exit.h"
Command* Exit::clone()const{
    Command* rez=new Exit();
    return rez;
}
string Exit::get_name()const{
    string rez="exit";
    return rez;
}
string Exit::get_arguments(){
  string msg="";
  queue<pair<string,string>>args;
  msg=JSON_templater(this->get_name(),args);
  return msg;
}
void Exit::exec(int sd,string msg){
  close(sd);
  exit(0);
}