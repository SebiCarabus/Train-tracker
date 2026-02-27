#include "MyStringFunctions.h"
#include <iostream>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
using namespace std;
#pragma once
class Command{
    protected:
    virtual void get_server_response(int sd);
    public:
    virtual Command* clone()const=0;
    virtual string get_name()const=0;
    virtual int syntax_check(string buffer);
    virtual string get_arguments()=0;
    virtual void exec(int sd,string msg)=0;
    virtual ~Command()=default;
};
