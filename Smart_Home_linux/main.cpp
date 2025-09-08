/***************************************************
 @Name :        小铭同学
 @Time :        2025-09-03
 @Email :       LiaoMingWJ233@163.com
 @Comment :     主函数
 @FileName :    main.cpp
 @Version :     1.0
****************************************************/


#include "widget.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);                                    
    Widget w;
    w.show();
    return a.exec();
}
