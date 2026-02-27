#include <string.h>
#include <string>
#include <sstream>
#include <iostream>
#include <queue>
#include <utility>
using namespace std;
void remove_spaces(string &buffer);
void remove_first_spaces(string &buffer);
void remove_last_spaces(string &buffer);
void trim_spaces(string &buffer);
void to_ascii_lower(string &buffer);
void read_command(string &buffer);
string JSON_templater(string name,queue<pair<string,string>> args);