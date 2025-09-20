#ifndef COMPILER_ONLIINE
#include "header.cpp"
#endif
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
        std::cout << "没有通过用例1,测试的值是:121" << std::endl;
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
        std::cout << "没有通过用例1,测试的值是:-10" << std::endl;
    }
}

int main()
{
    Test1();
    Test2();
    return 0;
}