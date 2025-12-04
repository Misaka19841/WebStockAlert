// ApplyRecord.cpp : 此文件包含 "main" 函数。程序执行将在此处开始并结束。
//
#include "MduserHandler.h"
#include <vector>


using namespace std;
map<string, int> M;

struct stock {
    string cn, no;
    int num;
    vector<pair<int,int> > price;
};
std::vector<stock> S;
void readCSVColumn(const std::string& filename) {
   
    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cerr << "无法打开文件: " << filename << std::endl;
        return;
    }

    std::string line;
    while (std::getline(file, line)) {

        std::stringstream ss(line);
        std::string cell;
        stock st;
        st.num = S.size();
        
        int colCount = 0;
        // 使用逗号分割
        while (std::getline(ss, cell, ',')) {
            if (colCount == 0) st.cn = cell;
            else st.no = cell;
            colCount++;
            
        }
        M[st.no] = st.num;
        S.push_back(st);
    }
    file.close();
    return;
}

bool email(string to_email,string futures_name,string alert_type,string price)
{
    string command = "python ./pyScripts/send_futures_alert.py \"" + to_email + "\" \""
        + futures_name + "\" \"" + alert_type + "\" " + price;
    // 调用Python脚本
    int result = system(command.c_str());

    if (result == 0) {
        cout << "✓ 邮件发送成功" << endl;
        return 0;
    }
    else {
        cout << "✗ 邮件发送失败" << endl;
        return 1;
    }
}

int main()
{
    readCSVColumn("data.csv");
    system("start start_ws.bat");
    system("start start_app.bat");


    // 使用制表符分隔的文件
    // auto data = readCSVColumn("data.tsv", 1, '\t');
    char** ppInstrument = (char**) malloc(int(S.size()) * sizeof (char*));
    for (int i = 0;i<S.size();i++) {
        stock x = S[i];
        //std::cout << x.no.size() << std::endl;
        ppInstrument[i] = (char*) malloc(int(x.no.size()) * sizeof(char));
        for (int j = 0;j < x.no.size();j++ ) {

            ppInstrument[i][j] = x.no[j];
        }
        ppInstrument[i][x.no.size()] = '\0';
    }

    
    CMduserHandler* mduser = new CMduserHandler;
    mduser->connect();

    mduser->login();
    
    mduser->subscribe(ppInstrument,S.size());
    Sleep(INFINITE);
}
