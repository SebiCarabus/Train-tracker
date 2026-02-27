#include "Help.h"
Command* Help::clone()const{
    Command* rez=new Help();
    return rez;
}
string Help::get_name()const{
    string rez="help";
    return rez;
}
string Help::get_arguments(){
    string msg="";
    queue<pair<string,string>>args;
    msg=JSON_templater(this->get_name(),args);
    return msg;
}
void Help::exec(int sd,string msg){
    cout<<endl;
    cout<<"The available commands are: "<<endl<<endl;
    cout<<"get_train_ids"<<endl;
    cout<<"get_train_schedule"<<endl;
    cout<<"get_arrivals"<<endl;
    cout<<"get_departures"<<endl;
    cout<<"get_train_options"<<endl;
    cout<<"get_train_delay"<<endl;
    cout<<"update_train_delay"<<endl;
    cout<<"reserve_seat"<<endl;
    cout<<"help"<<endl;
    cout<<"exit"<<endl<<endl;
}