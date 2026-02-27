#include "Command.h"
class GetDepartures:public Command{
    public:
    GetDepartures()=default;
    Command* clone()const override;
    string get_name()const override;
    string get_arguments()override;
    void exec(int sd,string msg)override;
};