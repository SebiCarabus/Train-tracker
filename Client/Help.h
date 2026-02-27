#include "Command.h"
class Help:public Command{
    public:
    Help()=default;
    Command* clone()const override;
    string get_name()const override;
    string get_arguments()override;
    void exec(int sd,string msg)override;
};