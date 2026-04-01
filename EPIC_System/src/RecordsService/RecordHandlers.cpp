#include "RecordHandlers.hpp"

#include "../AuthHelper.hpp"
#include "../JsonHelper.hpp"

#include <userver/formats/json/serialize.hpp>
#include <userver/server/http/http_status.hpp>

namespace EPIC::RecordsService {
std::string RecordsHandler::HandleRequestThrow(
    const userver::server::http::HttpRequest& req,
    userver::server::request::RequestContext&) const {
  int doctorId = RequireAuth(req);

  // Создание медицинской записи
  if (req.GetMethod() == userver::server::http::HttpMethod::kPost) {
    auto body = userver::formats::json::FromString(req.RequestBody());
    MedicalRecord r;
    r.patientId = body["patient_id"].As<int>(0);
    r.doctorId = doctorId;
    r.date = body["date"].As<std::string>("");
    r.diagnosis = body["diagnosis"].As<std::string>("");
    r.treatment = body["treatment"].As<std::string>("");
    r.notes = body["notes"].As<std::string>("");

    if (r.patientId == 0 || r.diagnosis.empty()) {
      req.SetResponseStatus(userver::server::http::HttpStatus::kBadRequest);
      return R"({"error":"patient_id and diagnosis are required"})";
    }

    if (!Storage::Instance().GetPatient(r.patientId)) {
      req.SetResponseStatus(userver::server::http::HttpStatus::kNotFound);
      return R"({"error":"Patient not found"})";
    }

    int id = Storage::Instance().AddRecord(r);
    r.id = id;

    req.SetResponseStatus(userver::server::http::HttpStatus::kCreated);
    return userver::formats::json::ToString(RecordToJson(r));
  }

  // Получение истории записей пациента
  if (req.HasArg("patient_id")) {
    int patientId;
    try {
      patientId = std::stoi(req.GetArg("patient_id"));
    } catch (const std::exception&) {
      req.SetResponseStatus(userver::server::http::HttpStatus::kBadRequest);
      return R"({"error":"Invalid patient_id"})";
    }
    if (!Storage::Instance().GetPatient(patientId)) {
      req.SetResponseStatus(userver::server::http::HttpStatus::kNotFound);
      return R"({"error":"Patient not found"})";
    }
    auto recs = Storage::Instance().GetPatientRecords(patientId);
    userver::formats::json::ValueBuilder arr(
        userver::formats::json::Type::kArray);
    for (const auto& r : recs) {
      arr.PushBack(RecordToJson(r));
    }
    return userver::formats::json::ToString(arr.ExtractValue());
  }

  req.SetResponseStatus(userver::server::http::HttpStatus::kBadRequest);
  return R"({"error":"Provide 'patient_id' query parameter or POST to create"})";
}

std::string RecordByIdHandler::HandleRequestThrow(
    const userver::server::http::HttpRequest& req,
    userver::server::request::RequestContext&) const {
  RequireAuth(req);

  int recordId;
  try {
    recordId = std::stoi(req.GetPathArg("id"));
  } catch (const std::exception&) {
    req.SetResponseStatus(userver::server::http::HttpStatus::kBadRequest);
    return R"({"error":"Invalid id"})";
  }
  auto record = Storage::Instance().GetRecord(recordId);
  if (!record) {
    req.SetResponseStatus(userver::server::http::HttpStatus::kNotFound);
    return R"({"error":"Record not found"})";
  }
  return userver::formats::json::ToString(RecordToJson(*record));
}

std::string PatientRecordsHandler::HandleRequestThrow(
    const userver::server::http::HttpRequest& req,
    userver::server::request::RequestContext&) const {
  int doctorId = RequireAuth(req);
  int patientId;
  try {
    patientId = std::stoi(req.GetPathArg("id"));
  } catch (const std::exception&) {
    req.SetResponseStatus(userver::server::http::HttpStatus::kBadRequest);
    return R"({"error":"Invalid id"})";
  }

  if (!Storage::Instance().GetPatient(patientId)) {
    req.SetResponseStatus(userver::server::http::HttpStatus::kNotFound);
    return R"({"error":"Patient not found"})";
  }

  // Добавление записи к пациенту
  if (req.GetMethod() == userver::server::http::HttpMethod::kPost) {
    auto body = userver::formats::json::FromString(req.RequestBody());
    MedicalRecord r;
    r.patientId = patientId;
    r.doctorId = doctorId;
    r.date = body["date"].As<std::string>("");
    r.diagnosis = body["diagnosis"].As<std::string>("");
    r.treatment = body["treatment"].As<std::string>("");
    r.notes = body["notes"].As<std::string>("");

    if (r.diagnosis.empty()) {
      req.SetResponseStatus(userver::server::http::HttpStatus::kBadRequest);
      return R"({"error":"diagnosis is required"})";
    }

    int id = Storage::Instance().AddRecord(r);
    r.id = id;

    req.SetResponseStatus(userver::server::http::HttpStatus::kCreated);
    return userver::formats::json::ToString(RecordToJson(r));
  }

  // Получение истории записей пациента
  auto recs = Storage::Instance().GetPatientRecords(patientId);
  userver::formats::json::ValueBuilder arr(
      userver::formats::json::Type::kArray);
  for (const auto& r : recs) {
    arr.PushBack(RecordToJson(r));
  }
  return userver::formats::json::ToString(arr.ExtractValue());
}
}  // namespace EPIC::RecordsService
