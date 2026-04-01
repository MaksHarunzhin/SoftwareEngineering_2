#pragma once
#include <string>

namespace EPIC {
struct User {
  int id;
  std::string login;
  std::string passwordHash;  // In production: bcrypt / argon2. Here: plain for
                             // simplicity.
  std::string firstName;
  std::string lastName;
  std::string role;  // "doctor" | "nurse" | "admin"
};

struct Patient {
  int id;
  std::string firstName;
  std::string lastName;
  std::string middleName;
  std::string birthDate;
  std::string policyNumber;  // OMS/DMS policy
  std::string phone;
};

struct MedicalRecord {
  int id;
  int patientId;
  int doctorId;
  std::string date;
  std::string diagnosis;
  std::string treatment;
  std::string notes;
};
}  // namespace EPIC
