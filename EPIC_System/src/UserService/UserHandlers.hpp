#pragma once

#include <userver/server/handlers/http_handler_base.hpp>

namespace EPIC::UserService {
// Поиск по логину, и маске: имя и фамилия
class UsersHandler final : public userver::server::handlers::HttpHandlerBase {
 public:
  static constexpr std::string_view kName = "handler-users";

  UsersHandler(const userver::components::ComponentConfig& config,
               const userver::components::ComponentContext& context)
      : HttpHandlerBase(config, context) {}

  std::string HandleRequestThrow(
      const userver::server::http::HttpRequest& req,
      userver::server::request::RequestContext&) const override;
};
}  // namespace EPIC::UserService
