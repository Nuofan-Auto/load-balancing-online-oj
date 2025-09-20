#include <iostream>
#include <boost/algorithm/string.hpp>
#include <vector>
#include <string>
#include <ctemplate/template.h>
// namespace test
// {
//     void test()
//     {
//         std::cout << haha << std::endl;
//     }

//     int haha = 5;
// }
int main()
{
    std::vector<std::string> tokens;
    const std::string str = "1      判断回文数 简单 1 30000";
    const std::string sep = " ";
    boost::split(tokens,str,boost::is_any_of(sep),boost::algorithm::token_compress_on);
    // test::test();
    // for(auto& e : tokens)
    // {
    //     std::cout << e << std::endl;
    // }
    std::cout << tokens.size() << std::endl;
    return 0;
}

// int main()
// {
//     std::string in_html = "./test.html";
//     std::string value = "比特就业课";

//     // 形成数据字典
//     ctemplate::TemplateDictionary root("test"); // unordered_map  test
//     root.SetValue("key", value);                // test.insert

//     // 获取要被渲染的网页对象:本质是一个对象模板`
//     ctemplate::Template *tpl = ctemplate::Template::GetTemplate(in_html, ctemplate::DO_NOT_STRIP);
//     if (!tpl)
//     {
//         std::cerr << "Failed to load template from: " << in_html << std::endl;
//         return -1;
//     }

//     // 添加字典数据到网页中:即html中
//     std::string out_html;
//     // tpl->Expand(&out_html, &root);//不会修改源文件内容的
//     if (tpl->Expand(&out_html, &root))
//     {
//         std::cout << "Rendered HTML:\n"
//                   << out_html << std::endl;
//     }
//     else
//     {
//         std::cerr << "Expand failed!" << std::endl;
//     }
//     return 0;
// }