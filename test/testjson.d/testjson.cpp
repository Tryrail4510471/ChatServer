#include "json.hpp"
using json = nlohmann::json;

#include <iostream>
#include <vector>
#include <map>
using namespace std;

void func1()
{
    json js;
    js["msg_type"] = 2;
    js["from"] = "zhang san";
    js["to"] = "li si";
    js["msg"] = "hello, what are you doing?";
    // cout << js << endl;

    string sendBuf = js.dump();
    cout << sendBuf.c_str() << endl;
}

void func2()
{
    
}

int main()
{
    func1();
    return 0;
}