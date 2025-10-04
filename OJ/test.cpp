#include <iostream>
// #include "comm/sand_box.hpp"

// int main()
// {
//     // Filter();
//     // int* ptr = new int;
//     // *ptr = 5;
//     // std::cout << "haha" << std::endl;
//     // return 0;
// }

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
// using namespace ns_sandbox;
using namespace std;

class Solution{
    public:
        bool isPalindrome(int x)
        {
            //code here
            return true;
        }
};

//上述条件编译，最终在编译时会裁剪，仅用于写代码时不要报错

void Test1()
{
    bool ret = Solution().isPalindrome(121);
    if(ret)
    {
        std::cout << "通过用例1,测试121通过 ... OK!" << std::endl;
    }
    else
    {
        std::cerr << "没有通过用例1,测试的值是:121" << std::endl;
    }
}

void Test2()
{
    bool ret = Solution().isPalindrome(-10);
    if(!ret)
    {
        std::cout << "通过用例1,测试-10通过 ... OK!" << std::endl;
    }
    else
    {
        std::cerr<< "没有通过用例1,测试的值是:-10" << std::endl;
    }
}

int main()
{
    // Filter();
    extern char** environ;
    std::cout << environ << std::endl;
    Test1();
    Test2();
    return 0;
}