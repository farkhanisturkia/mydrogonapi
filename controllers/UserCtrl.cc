// controllers/UserCtrl.cc
#include "UserCtrl.h"          // INI YANG WAJIB DITAMBAHKAN!
#include <pqxx/pqxx>
#include <drogon/HttpResponse.h>

using namespace drogon;

void UserCtrl::getUsers(const HttpRequestPtr& req,
                        std::function<void (const HttpResponsePtr &)> &&callback)
{
    // ... kode kamu yang sama seperti sebelumnya
    try {
        pqxx::connection conn("dbname=mydatabase user=postgres password=postgres host=db port=5432");
        pqxx::work txn(conn);
        auto r = txn.exec("SELECT id, name, email, created_at FROM users ORDER BY id");

        Json::Value json;
        Json::Value arr(Json::arrayValue);
        for (auto row : r) {
            Json::Value user;
            user["id"] = row["id"].as<int>();
            user["name"] = row["name"].as<std::string>();
            user["email"] = row["email"].as<std::string>();
            user["created_at"] = row["created_at"].as<std::string>();
            arr.append(user);
        }
        json["users"] = arr;
        json["count"] = static_cast<int>(r.size());

        auto resp = HttpResponse::newHttpJsonResponse(json);
        callback(resp);
    }
    catch (const std::exception &e) {
        Json::Value err;
        err["error"] = e.what();
        auto resp = HttpResponse::newHttpJsonResponse(err);
        resp->setStatusCode(k500InternalServerError);
        callback(resp);
    }
}

void UserCtrl::createUser(const HttpRequestPtr &req,
                          std::function<void(const HttpResponsePtr &)> &&callback)
{
    auto jsonPtr = req->getJsonObject();
    if (!jsonPtr || !(*jsonPtr).isMember("name") || !(*jsonPtr).isMember("email")) {
        Json::Value err;
        err["error"] = "Missing name or email";
        auto resp = HttpResponse::newHttpJsonResponse(err);
        resp->setStatusCode(k400BadRequest);
        callback(resp);
        return;
    }

    std::string name = (*jsonPtr)["name"].asString();
    std::string email = (*jsonPtr)["email"].asString();

    try {
        pqxx::connection conn("dbname=mydatabase user=postgres password=postgres host=db port=5432");
        pqxx::work txn(conn);

        auto r = txn.exec_params(
            "INSERT INTO users (name, email) VALUES ($1, $2) RETURNING id",
            name, email);

        txn.commit();

        Json::Value ret;
        ret["message"] = "User created successfully";
        ret["id"] = r[0][0].as<int>();

        auto resp = HttpResponse::newHttpJsonResponse(ret);
        resp->setStatusCode(k201Created);
        callback(resp);
    }
    catch (const std::exception &e) {
        Json::Value err;
        err["error"] = e.what();
        auto resp = HttpResponse::newHttpJsonResponse(err);
        resp->setStatusCode(k500InternalServerError);
        callback(resp);
    }
}