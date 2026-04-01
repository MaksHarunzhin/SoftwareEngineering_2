#include "Storage.hpp"

#include <iomanip>
#include <random>
#include <sstream>

namespace EPIC {
Storage& Storage::Instance() {
  static Storage inst;
  return inst;
}

std::string Storage::CreateSession(int userId) {
  std::lock_guard lock(mutex_);
  std::string token = GenerateToken();
  sessions_[token] = userId;
  return token;
}

std::optional<int> Storage::ValidateSession(const std::string& token) const {
  std::lock_guard lock(mutex_);
  auto it = sessions_.find(token);
  if (it == sessions_.end()) {
    return std::nullopt;
  }
  return it->second;
}

void Storage::DeleteSession(const std::string& token) {
  std::lock_guard lock(mutex_);
  sessions_.erase(token);
}

int Storage::AddUser(User u) {
  std::lock_guard lock(mutex_);
  u.id = ++nextUserId_;
  users_[u.id] = u;
  return u.id;
}

std::optional<User> Storage::FindUserByLogin(const std::string& login) const {
  std::lock_guard lock(mutex_);
  for (const auto& [id, u] : users_) {
    if (u.login == login) {
      return u;
    }
  }
  return std::nullopt;
}

std::vector<User> Storage::FindUsersByName(const std::string& mask) const {
  std::lock_guard lock(mutex_);
  std::vector<User> result;
  std::string lowerMask = ToLower(mask);
  for (const auto& [id, u] : users_) {
    std::string full = ToLower(u.firstName + " " + u.lastName);
    if (full.find(lowerMask) != std::string::npos) {
      result.push_back(u);
    }
  }
  return result;
}

std::optional<User> Storage::GetUser(int id) const {
  std::lock_guard lock(mutex_);
  auto it = users_.find(id);
  if (it == users_.end()) {
    return std::nullopt;
  }
  return it->second;
}

int Storage::AddPatient(Patient p) {
  std::lock_guard lock(mutex_);
  p.id = ++nextPatientId_;
  patients_[p.id] = p;
  return p.id;
}

std::optional<Patient> Storage::GetPatient(int id) const {
  std::lock_guard lock(mutex_);
  auto it = patients_.find(id);
  if (it == patients_.end()) {
    return std::nullopt;
  }
  return it->second;
}

std::vector<Patient> Storage::FindPatientsByName(
    const std::string& mask) const {
  std::lock_guard lock(mutex_);
  std::vector<Patient> result;
  std::string lowerMask = ToLower(mask);
  for (const auto& [id, p] : patients_) {
    std::string full =
        ToLower(p.firstName + " " + p.lastName + " " + p.middleName);
    if (full.find(lowerMask) != std::string::npos) {
      result.push_back(p);
    }
  }
  return result;
}

int Storage::AddRecord(MedicalRecord r) {
  std::lock_guard lock(mutex_);
  r.id = ++nextRecordId_;
  records_[r.id] = r;
  return r.id;
}

std::optional<MedicalRecord> Storage::GetRecord(int id) const {
  std::lock_guard lock(mutex_);
  auto it = records_.find(id);
  if (it == records_.end()) {
    return std::nullopt;
  }
  return it->second;
}

std::vector<MedicalRecord> Storage::GetPatientRecords(int patientId) const {
  std::lock_guard lock(mutex_);
  std::vector<MedicalRecord> result;
  for (const auto& [id, r] : records_) {
    if (r.patientId == patientId) {
      result.push_back(r);
    }
  }
  return result;
}

std::string Storage::ToLower(std::string s) {
  for (auto& c : s) {
    c = static_cast<char>(std::tolower(c));
  }
  return s;
}

std::string Storage::GenerateToken() {
  static std::mt19937_64 rng{std::random_device{}()};
  static std::uniform_int_distribution<uint64_t> dist;
  std::ostringstream oss;
  oss << std::hex << std::setfill('0') << std::setw(16) << dist(rng)
      << std::setw(16) << dist(rng);
  return oss.str();
}
}  // namespace EPIC
