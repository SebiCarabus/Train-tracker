#include "Command.h"
class Exit:public Command{
    public:
    Exit()=default;
    Command* clone()const override;
    string get_name()const override;
    string get_arguments()override;
    void exec(int sd,string msg)override;
};