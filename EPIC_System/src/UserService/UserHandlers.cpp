#include "UserHandlers.hpp"

#include "../AuthHelper.hpp"
#include "../JsonHelper.hpp"
#include "../Storage.hpp"

#include <userver/formats/json/serialize.hpp>
#include <userver/formats/json/value_builder.hpp>
#include <userver/server/http/http_status.hpp>

namespace EPIC::UserService {
std::string UsersHandler::HandleRequestThrow(
    const userver::server::http::HttpRequest& req,
    userver::server::request::RequestContext&) const {
  RequireAuth(req);

  // Поиск пользователя по логину
  if (req.HasArg("login")) {
    auto user = Storage::Instance().FindUserByLogin(req.GetArg("login"));
    if (!user) {
      req.SetResponseStatus(userver::server::http::HttpStatus::kNotFound);
      return R"({"error":"User not found"})";
    }
    return userver::formats::json::ToString(UserToJson(*user));
  }

  // Поиск пользователя по маске имени и фамилии
  if (req.HasArg("name")) {
    auto users = Storage::Instance().FindUsersByName(req.GetArg("name"));
    userver::formats::json::ValueBuilder arr(
        userver::formats::json::Type::kArray);
    for (const auto& u : users) {
      arr.PushBack(UserToJson(u));
    }
    return userver::formats::json::ToString(arr.ExtractValue());
  }

  req.SetResponseStatus(userver::server::http::HttpStatus::kBadRequest);
  return R"({"error":"Provide 'login' or 'name' query parameter"})";
}
}  // namespace EPIC::UserService