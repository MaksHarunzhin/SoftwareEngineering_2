#pragma once
#include <string>

namespace EPIC {
struct User {
  int id;
  std::string login;
  std::string password_hash;  // In production: bcrypt / argon2. Here: plain for
                              // simplicity.
  std::string first_name;
  std::string last_name;
  std::string role;  // "doctor" | "nurse" | "admin"
};

struct Patient {
  int id;
  std::string first_name;
  std::string last_name;
  std::string middle_name;
  std::string birth_date;
  std::string policy_number;  // OMS/DMS policy
  std::string phone;
};

struct MedicalRecord {
  int id;
  int patient_id;
  int doctor_id;
  std::string date;
  std::string diagnosis;
  std::string treatment;
  std::string notes;
};
}  // namespace EPIC