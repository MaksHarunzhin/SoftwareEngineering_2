#pragma once

#include <string>
#include <string_view>
#include "DTO.hpp"

#include <userver/components/component_list.hpp>

namespace EPIC {
class Storage {
 public:
  static Storage& Instance();

  // Функции для реализации управления рабочими сессиями и аутентификацией
  std::string CreateSession(int user_id);
  std::optional<int> ValidateSession(const std::string& token) const;
  void DeleteSession(const std::string& token);

  // Функции для реализации сервиса пользователей
  int AddUser(User u);
  std::optional<User> FindUserByLogin(const std::string& login) const;
  std::vector<User> FindUsersByName(const std::string& mask) const;
  std::optional<User> GetUser(int id) const;

  // Функции для реализации сервиса пациентов
  int AddPatient(Patient p);
  std::optional<Patient> GetPatient(int id) const;
  std::vector<Patient> FindPatientsByName(const std::string& mask) const;

  // Функции для реализации сервиса записей
  int AddRecord(MedicalRecord r);
  std::optional<MedicalRecord> GetRecord(int id) const;
  std::vector<MedicalRecord> GetPatientRecords(int patient_id) const;

 private:
  Storage() = default;

  static std::string ToLower(std::string s);
  static std::string GenerateToken();

  mutable std::mutex mutex_;

  std::unordered_map<int, User> users_;
  std::unordered_map<int, Patient> patients_;
  std::unordered_map<int, MedicalRecord> records_;
  std::unordered_map<std::string, int> sessions_;

  int next_user_id_ = 0;
  int next_patient_id_ = 0;
  int next_record_id_ = 0;
};
}  // namespace EPIC
