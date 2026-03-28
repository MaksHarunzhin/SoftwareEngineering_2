#include "AuthHandlers.hpp"

#include "../AuthHelper.hpp"
#include "../JsonHelper.hpp"
#include "../Storage.hpp"

#include <userver/formats/json/serialize.hpp>
#include <userver/formats/json/value_builder.hpp>
#include <userver/server/http/http_status.hpp>

namespace EPIC::UserService {
std::string RegisterHandler::HandleRequestThrow(
    const userver::server::http::HttpRequest& req,
    userver::server::request::RequestContext&) const {
  auto body = userver::formats::json::FromString(req.RequestBody());
  std::string login = body["login"].As<std::string>("");
  std::string password = body["password"].As<std::string>("");
  std::string first_name = body["first_name"].As<std::string>("");
  std::string last_name = body["last_name"].As<std::string>("");
  std::string role = body["role"].As<std::string>("doctor");

  if (login.empty() || password.empty()) {
    req.SetResponseStatus(userver::server::http::HttpStatus::kBadRequest);
    return R"({"error":"login and password are required"})";
  }

  if (role != "doctor" && role != "nurse" && role != "admin") {
    req.SetResponseStatus(userver::server::http::HttpStatus::kBadRequest);
    return R"({"error":"role must be one of: doctor, nurse, admin"})";
  }

  if (Storage::Instance().FindUserByLogin(login)) {
    req.SetResponseStatus(userver::server::http::HttpStatus::kConflict);
    return R"({"error":"User with this login already exists"})";
  }

  User u;
  u.login = login;
  u.password_hash = password;
  u.first_name = first_name;
  u.last_name = last_name;
  u.role = role;

  int id = Storage::Instance().AddUser(u);
  u.id = id;

  req.SetResponseStatus(userver::server::http::HttpStatus::kCreated);
  userver::formats::json::ValueBuilder resp;
  resp["id"] = id;
  resp["login"] = login;
  return userver::formats::json::ToString(resp.ExtractValue());
}

std::string LoginHandler::HandleRequestThrow(
    const userver::server::http::HttpRequest& req,
    userver::server::request::RequestContext&) const {
  auto body = userver::formats::json::FromString(req.RequestBody());
  std::string login = body["login"].As<std::string>("");
  std::string password = body["password"].As<std::string>("");

  auto user = Storage::Instance().FindUserByLogin(login);
  if (!user || user->password_hash != password) {
    req.SetResponseStatus(userver::server::http::HttpStatus::kUnauthorized);
    return R"({"error":"Invalid login or password"})";
  }

  std::string token = Storage::Instance().CreateSession(user->id);

  userver::formats::json::ValueBuilder resp;
  resp["token"] = token;
  resp["user_id"] = user->id;
  resp["role"] = user->role;
  return userver::formats::json::ToString(resp.ExtractValue());
}

std::string LogoutHandler::HandleRequestThrow(
    const userver::server::http::HttpRequest& req,
    userver::server::request::RequestContext&) const {
  RequireAuth(req);
  const std::string& auth = req.GetHeader("Authorization");
  Storage::Instance().DeleteSession(auth.substr(7));
  return R"({"message":"Logged out"})";
}
}  // namespace EPIC::UserService