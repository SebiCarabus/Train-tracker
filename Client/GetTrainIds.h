#include "Command.h"
class GetTrainIds:public Command{
    public:
    GetTrainIds()=default;
    Command* clone()const override;
    string get_name()const override;
    string get_arguments()override;
    void exec(int sd,string msg)override;
};