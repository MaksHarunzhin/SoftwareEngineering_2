#pragma once
#include "DTO.hpp"

#include <userver/formats/json/value.hpp>
#include <userver/formats/json/value_builder.hpp>

namespace EPIC {
userver::formats::json::Value UserToJson(const User& u);
userver::formats::json::Value PatientToJson(const Patient& p);
userver::formats::json::Value RecordToJson(const MedicalRecord& r);
}  // namespace EPIC