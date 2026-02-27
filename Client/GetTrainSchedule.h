#include "Command.h"
class GetTrainSchedule:public Command{
    public:
    GetTrainSchedule()=default;
    Command* clone()const override;
    string get_name()const override;
    string get_arguments()override;
    void exec(int sd,string msg)override;
};