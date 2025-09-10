#pragma once 
#include "hv/HttpClient.h"
#include "hv/json.hpp"
#include <iostream>
#include <vector>

namespace io::login {
struct Pos{
    int id;
    float x;
    float y;
    uint64_t ts; //时间戳
};

class Login {
    using json =  nlohmann::json;
private:
    hv::HttpClient* client_;
    int id_; //用户id
    std::string url_;
    int other_player_;
    std::vector<Pos> pos_; //记录位置

public:
    Login();
    ~Login(){delete client_;}
    void updatePos(int x,int y); //更新位置
    void test();
    //getters and setters
    int getId() const{return id_;}
    void setId(int id) {id_ = id;}
    std::string getUrl() const {return url_;}
    void setUrl(std::string url) {url_ = url;}
    int getOtherPlayer() const {return other_player_;}
    void setOtherPlayer(int other_player) {other_player_ = other_player;}
    std::vector<Pos> getPos() const {return pos_;}
    void setPos(std::vector<Pos> pos) {pos_ = pos;}
    hv::HttpClient* getClient() const {return client_;}
};
}