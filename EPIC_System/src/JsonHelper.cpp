#include "JsonHelper.hpp"

namespace EPIC {
userver::formats::json::Value UserToJson(const User& u) {
  userver::formats::json::ValueBuilder b;
  b["id"] = u.id;
  b["login"] = u.login;
  b["first_name"] = u.first_name;
  b["last_name"] = u.last_name;
  b["role"] = u.role;
  return b.ExtractValue();
}

userver::formats::json::Value PatientToJson(const Patient& p) {
  userver::formats::json::ValueBuilder b;
  b["id"] = p.id;
  b["first_name"] = p.first_name;
  b["last_name"] = p.last_name;
  b["middle_name"] = p.middle_name;
  b["birth_date"] = p.birth_date;
  b["policy_number"] = p.policy_number;
  b["phone"] = p.phone;
  return b.ExtractValue();
}

userver::formats::json::Value RecordToJson(const MedicalRecord& r) {
  userver::formats::json::ValueBuilder b;
  b["id"] = r.id;
  b["patient_id"] = r.patient_id;
  b["doctor_id"] = r.doctor_id;
  b["date"] = r.date;
  b["diagnosis"] = r.diagnosis;
  b["treatment"] = r.treatment;
  b["notes"] = r.notes;
  return b.ExtractValue();
}
}  // namespace EPIC