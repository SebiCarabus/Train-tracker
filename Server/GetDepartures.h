#include "Command.h"
class GetDepartures:public Command{
    public:
    GetDepartures()=default;
    Command* clone()const override;
    string get_name()const override;
    string exec(string data,TrainDB &t_db,shared_mutex &mutex_t_db)override;
};