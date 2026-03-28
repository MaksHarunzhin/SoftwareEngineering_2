#pragma once

#include <userver/server/handlers/http_handler_base.hpp>

namespace EPIC::RecordsService {
// Создание медицинской записи и получение истории записей пациента
class RecordsHandler final : public userver::server::handlers::HttpHandlerBase {
 public:
  static constexpr std::string_view kName = "handler-records";
  using HttpHandlerBase::HttpHandlerBase;

  std::string HandleRequestThrow(
      const userver::server::http::HttpRequest& req,
      userver::server::request::RequestContext&) const override;
};

// Получение записи по коду
class RecordByIdHandler final
    : public userver::server::handlers::HttpHandlerBase {
 public:
  static constexpr std::string_view kName = "handler-record-by-id";
  using HttpHandlerBase::HttpHandlerBase;

  std::string HandleRequestThrow(
      const userver::server::http::HttpRequest& req,
      userver::server::request::RequestContext&) const override;
};

// Добавление записи к пациенту и получение истории записей пациента (другой
// маршрут)
class PatientRecordsHandler final
    : public userver::server::handlers::HttpHandlerBase {
 public:
  static constexpr std::string_view kName = "handler-patient-records";
  using HttpHandlerBase::HttpHandlerBase;

  std::string HandleRequestThrow(
      const userver::server::http::HttpRequest& req,
      userver::server::request::RequestContext&) const override;
};
}  // namespace EPIC::RecordsService