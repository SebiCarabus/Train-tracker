#include "Command.h"
class GetTrainDelay:public Command{
    public:
    GetTrainDelay()=default;
    Command* clone()const override;
    string get_name()const override;
    string get_arguments()override;
    void exec(int sd,string msg)override;
};