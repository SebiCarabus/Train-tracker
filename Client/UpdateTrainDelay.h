#include "Command.h"
class UpdateTrainDelay:public Command{
    public:
    UpdateTrainDelay()=default;
    Command* clone()const override;
    string get_name()const override;
    string get_arguments()override;
    void exec(int sd,string msg)override;
};