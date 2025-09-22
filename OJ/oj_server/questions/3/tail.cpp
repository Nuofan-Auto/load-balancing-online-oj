#ifndef COMPILE_ONLINE
#include "header.cpp"
#endif
//上述条件编译，最终在编译时会裁剪，仅用于写代码时不要报错

void Test1()
{
    int ret = Solution().Add(1,2);
    if(ret == 3)
    {
        std::cout << "通过用例1" << std::endl;
    }
    else
    {
        std::cerr << "没有通过用例1" << std::endl;
    }
}

void Test2()
{
    int ret = Solution().Add(-1,-2);
    if(ret == -3)
    {
        std::cout << "通过用例2" << std::endl;
    }
    else
    {
        std::cerr<< "没有通过用例2" << std::endl;
    }
}

int main()
{
    Test1();
    Test2();
    return 0;
}