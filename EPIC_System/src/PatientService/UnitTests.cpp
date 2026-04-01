#include <userver/utest/utest.hpp>

#include "../Storage.hpp"

// ==================== AddPatient ====================

UTEST(PatientStorage, AddPatientReturnsPositiveId) {
  auto& storage = EPIC::Storage::Instance();

  EPIC::Patient p;
  p.firstName = "Пётр";
  p.lastName = "Петров";
  p.middleName = "Сергеевич";
  p.birthDate = "1990-05-15";
  p.policyNumber = "1234567890";
  p.phone = "+79001234567";

  int id = storage.AddPatient(p);
  EXPECT_GT(id, 0);
}

UTEST(PatientStorage, AddPatientIdsIncrement) {
  auto& storage = EPIC::Storage::Instance();

  EPIC::Patient p1;
  p1.firstName = "A";
  p1.lastName = "B";

  EPIC::Patient p2;
  p2.firstName = "C";
  p2.lastName = "D";

  int id1 = storage.AddPatient(p1);
  int id2 = storage.AddPatient(p2);
  EXPECT_GT(id2, id1);
}

// ==================== GetPatient ====================

UTEST(PatientStorage, GetPatientByIdSuccess) {
  auto& storage = EPIC::Storage::Instance();

  EPIC::Patient p;
  p.firstName = "Иван";
  p.lastName = "Сидоров";
  p.middleName = "Петрович";
  p.birthDate = "1985-12-01";
  p.policyNumber = "9876543210";
  p.phone = "+79009876543";

  int id = storage.AddPatient(p);

  auto found = storage.GetPatient(id);
  ASSERT_TRUE(found.has_value());
  EXPECT_EQ(found->id, id);
  EXPECT_EQ(found->firstName, "Иван");
  EXPECT_EQ(found->lastName, "Сидоров");
  EXPECT_EQ(found->middleName, "Петрович");
  EXPECT_EQ(found->birthDate, "1985-12-01");
  EXPECT_EQ(found->policyNumber, "9876543210");
  EXPECT_EQ(found->phone, "+79009876543");
}

UTEST(PatientStorage, GetPatientByIdNotFound) {
  auto& storage = EPIC::Storage::Instance();

  auto found = storage.GetPatient(999999);
  EXPECT_FALSE(found.has_value());
}

// ==================== FindPatientsByName ====================

UTEST(PatientStorage, FindPatientsByNameCaseInsensitive) {
  auto& storage = EPIC::Storage::Instance();

  EPIC::Patient p;
  p.firstName = "Uniquepatientabc";
  p.lastName = "Testlastdef";
  p.middleName = "Mid";

  storage.AddPatient(p);

  auto results = storage.FindPatientsByName("uniquepatientabc");
  ASSERT_GE(results.size(), 1u);
  EXPECT_EQ(results[0].firstName, "Uniquepatientabc");
}

UTEST(PatientStorage, FindPatientsByLastName) {
  auto& storage = EPIC::Storage::Instance();

  EPIC::Patient p;
  p.firstName = "X";
  p.lastName = "Rarenamelastxyz";
  p.middleName = "";

  storage.AddPatient(p);

  auto results = storage.FindPatientsByName("rarenamelastxyz");
  ASSERT_GE(results.size(), 1u);
  EXPECT_EQ(results[0].lastName, "Rarenamelastxyz");
}

UTEST(PatientStorage, FindPatientsByMiddleName) {
  auto& storage = EPIC::Storage::Instance();

  EPIC::Patient p;
  p.firstName = "Y";
  p.lastName = "Z";
  p.middleName = "Raremiddlexyz";

  storage.AddPatient(p);

  auto results = storage.FindPatientsByName("raremiddlexyz");
  ASSERT_GE(results.size(), 1u);
  EXPECT_EQ(results[0].middleName, "Raremiddlexyz");
}

UTEST(PatientStorage, FindPatientsByNameNoMatch) {
  auto& storage = EPIC::Storage::Instance();

  auto results = storage.FindPatientsByName("zzz_patient_no_match_zzz");
  EXPECT_TRUE(results.empty());
}
