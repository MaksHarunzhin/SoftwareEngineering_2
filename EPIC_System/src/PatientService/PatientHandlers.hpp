#pragma once

#include <userver/server/handlers/http_handler_base.hpp>

namespace EPIC::PatientService {

// Регистрация пациента и поиск пациента по маске
class PatientsHandler final
    : public userver::server::handlers::HttpHandlerBase {
 public:
  static constexpr std::string_view kName = "handler-patients";
  using HttpHandlerBase::HttpHandlerBase;

  std::string HandleRequestThrow(
      const userver::server::http::HttpRequest& req,
      userver::server::request::RequestContext&) const override;
};

// Получение пациента по id
class PatientByIdHandler final
    : public userver::server::handlers::HttpHandlerBase {
 public:
  static constexpr std::string_view kName = "handler-patient-by-id";
  using HttpHandlerBase::HttpHandlerBase;

  std::string HandleRequestThrow(
      const userver::server::http::HttpRequest& req,
      userver::server::request::RequestContext&) const override;
};
}  // namespace EPIC::PatientService