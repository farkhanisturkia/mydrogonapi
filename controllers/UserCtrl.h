// UserCtrl.h
#pragma once
#include <drogon/HttpController.h>
using namespace drogon;

class UserCtrl : public drogon::HttpController<UserCtrl>
{
  public:
    METHOD_LIST_BEGIN
    ADD_METHOD_TO(UserCtrl::getUsers, "/api/users", Get);
    // ← HAPUS parameter name,email di sini
    ADD_METHOD_TO(UserCtrl::createUser, "/api/users", Post);
    METHOD_LIST_END

    void getUsers(const HttpRequestPtr &req,
                  std::function<void(const HttpResponsePtr &)> &&callback);

    // ← HAPUS parameter name dan email
    void createUser(const HttpRequestPtr &req,
                    std::function<void(const HttpResponsePtr &)> &&callback);
};