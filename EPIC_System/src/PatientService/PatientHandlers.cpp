#include "PatientHandlers.hpp"

#include "../AuthHelper.hpp"
#include "../JsonHelper.hpp"
#include "../Storage.hpp"

#include <userver/formats/json/serialize.hpp>
#include <userver/formats/json/value_builder.hpp>
#include <userver/server/http/http_status.hpp>

namespace EPIC::PatientService {
std::string PatientsHandler::HandleRequestThrow(
    const userver::server::http::HttpRequest& req,
    userver::server::request::RequestContext&) const {
  RequireAuth(req);

  // Регистрация пациента
  if (req.GetMethod() == userver::server::http::HttpMethod::kPost) {
    auto body = userver::formats::json::FromString(req.RequestBody());
    Patient p;
    p.first_name = body["first_name"].As<std::string>("");
    p.last_name = body["last_name"].As<std::string>("");
    p.middle_name = body["middle_name"].As<std::string>("");
    p.birth_date = body["birth_date"].As<std::string>("");
    p.policy_number = body["policy_number"].As<std::string>("");
    p.phone = body["phone"].As<std::string>("");

    if (p.first_name.empty() || p.last_name.empty()) {
      req.SetResponseStatus(userver::server::http::HttpStatus::kBadRequest);
      return R"({"error":"first_name and last_name are required"})";
    }

    int id = Storage::Instance().AddPatient(p);
    p.id = id;

    req.SetResponseStatus(userver::server::http::HttpStatus::kCreated);
    return userver::formats::json::ToString(PatientToJson(p));
  }

  // Поиск пациента по маске ФИО
  if (req.HasArg("name")) {
    auto patients = Storage::Instance().FindPatientsByName(req.GetArg("name"));
    userver::formats::json::ValueBuilder arr(
        userver::formats::json::Type::kArray);
    for (const auto& p : patients) arr.PushBack(PatientToJson(p));
    return userver::formats::json::ToString(arr.ExtractValue());
  }

  req.SetResponseStatus(userver::server::http::HttpStatus::kBadRequest);
  return R"({"error":"Provide 'name' query parameter or POST to register"})";
}

std::string PatientByIdHandler::HandleRequestThrow(
    const userver::server::http::HttpRequest& req,
    userver::server::request::RequestContext&) const {
  RequireAuth(req);

  int patient_id;
  try {
    patient_id = std::stoi(req.GetPathArg("id"));
  } catch (const std::exception&) {
    req.SetResponseStatus(userver::server::http::HttpStatus::kBadRequest);
    return R"({"error":"Invalid id"})";
  }
  auto patient = Storage::Instance().GetPatient(patient_id);
  if (!patient) {
    req.SetResponseStatus(userver::server::http::HttpStatus::kNotFound);
    return R"({"error":"Patient not found"})";
  }
  return userver::formats::json::ToString(PatientToJson(*patient));
}
}  // namespace EPIC::PatientService