#include "Command.h"
class ReserveSeat:public Command{
    public:
    ReserveSeat()=default;
    Command* clone()const override;
    string get_name()const override;
    string get_arguments()override;
    void exec(int sd,string msg)override;
};