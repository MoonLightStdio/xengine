#include "login.h"
#include <fstream>
#include "spdlog/spdlog.h"
namespace io::login {


Login::Login():other_player_(0){
    client_ = new hv::HttpClient();
    HttpResponse response;
    HttpRequest request;
    using json = nlohmann::json;
    json j;
    std::ifstream ifs("assets/url.json");
    if(!ifs.is_open()){
        spdlog::error("url.json open failed");
        return;
    }
    ifs >> j;
    std::string host = j.value("host","123.56.130.110") ;
    int port = j.value("port",8080);
    url_ = host + ":" + std::to_string(port);
    std::string path = "/login";
    request.url =url_; //设置请求url
    request.method = HTTP_POST; //设置请求方法
    request.path = path; //设置请求路径
    request.headers["Content-Type"] = "application/json"; //设置请求头
    request.body = "{\}";
    int ret=client_->send(&request, &response); //发送请求
    if(ret==-1){
        spdlog::error("login send failed");
        return;
    }
    if(response.status_code!=200){
        spdlog::error("login failed");
    }
    spdlog::info("login success");
    json js = json::parse(response.body);
    id_ = js.value("id",0);
}
void Login::updatePos(int x,int y)
{
    HttpResponse response;
    HttpRequest request;
    using json = nlohmann::json;
    std::string path = "/pos";
    request.url =url_; //设置请求url
    request.method = HTTP_POST; //设置请求方法
    request.path = path; //设置请求路径
    request.headers["Content-Type"] = "application/json"; //设置请求头
    json j;
    j["id"] = id_;
    j["x"] = x;
    j["y"] = y;
    j["ts"] = time(nullptr);
    std::string body = j.dump();
    request.body = body;
    int ret=client_->send(&request, &response); //发送请求
    if(ret==-1){
        
        spdlog::error("updatePos send failed");
        return;
    }
    if(response.status_code!=200){
        
        spdlog::error("updatePos failed");
        return ;
    }else{
        std::vector<Pos> pos;
        json j = json::parse(response.body);
        for(auto& i:j){
            Pos p;
            p.id = i.value("id",0);
            p.x = i.value("x",0);
            p.y = i.value("y",0);
            pos.push_back(p);
        }
        pos_ = pos;
    }
}
void Login::test()
{
    spdlog::info("test");
    for(int i = 0;i<100;i++){
        updatePos(i,i);
        for(auto& p:pos_){
            spdlog::info("id:{},x:{},y:{}",p.id,p.x,p.y);
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(5000));

    }
}
}