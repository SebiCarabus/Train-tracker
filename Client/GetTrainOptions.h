#include "Command.h"
class GetTrainOptions:public Command{
    public:
    GetTrainOptions()=default;
    Command* clone()const override;
    string get_name()const override;
    string get_arguments()override;
    void exec(int sd,string msg)override;
};
