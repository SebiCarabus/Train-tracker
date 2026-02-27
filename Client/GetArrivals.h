#include "Command.h"
class GetArrivals:public Command{
    public:
    GetArrivals()=default;
    Command* clone()const override;
    string get_name()const override;
    string get_arguments()override;
    void exec(int sd,string msg)override;
};