#include "JsonHelper.hpp"

namespace EPIC {
userver::formats::json::Value UserToJson(const User& u) {
  userver::formats::json::ValueBuilder b;
  b["id"] = u.id;
  b["login"] = u.login;
  b["first_name"] = u.firstName;
  b["last_name"] = u.lastName;
  b["role"] = u.role;
  return b.ExtractValue();
}

userver::formats::json::Value PatientToJson(const Patient& p) {
  userver::formats::json::ValueBuilder b;
  b["id"] = p.id;
  b["first_name"] = p.firstName;
  b["last_name"] = p.lastName;
  b["middle_name"] = p.middleName;
  b["birth_date"] = p.birthDate;
  b["policy_number"] = p.policyNumber;
  b["phone"] = p.phone;
  return b.ExtractValue();
}

userver::formats::json::Value RecordToJson(const MedicalRecord& r) {
  userver::formats::json::ValueBuilder b;
  b["id"] = r.id;
  b["patient_id"] = r.patientId;
  b["doctor_id"] = r.doctorId;
  b["date"] = r.date;
  b["diagnosis"] = r.diagnosis;
  b["treatment"] = r.treatment;
  b["notes"] = r.notes;
  return b.ExtractValue();
}
}  // namespace EPIC
