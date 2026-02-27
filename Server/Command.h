#include "MyStringFunctions.h"
#include <iostream>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <mutex>
#include <nlohmann/json.hpp>
#include "XML_Parser.h"
#include <tabulate/table.hpp>
using json=nlohmann::json;
using namespace std;
#pragma once
class Command{
    public:
    virtual Command* clone()const=0;
    virtual string get_name()const=0;
    virtual string exec(string data,TrainDB &t_db,shared_mutex &mutex_t_db)=0;
    virtual ~Command()=default;
};
