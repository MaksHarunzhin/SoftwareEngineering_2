#include <userver/utest/utest.hpp>

#include "../Storage.hpp"

// ==================== AddPatient ====================

UTEST(PatientStorage, AddPatientReturnsPositiveId) {
  auto& storage = EPIC::Storage::Instance();

  EPIC::Patient p;
  p.first_name = "Пётр";
  p.last_name = "Петров";
  p.middle_name = "Сергеевич";
  p.birth_date = "1990-05-15";
  p.policy_number = "1234567890";
  p.phone = "+79001234567";

  int id = storage.AddPatient(p);
  EXPECT_GT(id, 0);
}

UTEST(PatientStorage, AddPatientIdsIncrement) {
  auto& storage = EPIC::Storage::Instance();

  EPIC::Patient p1;
  p1.first_name = "A";
  p1.last_name = "B";

  EPIC::Patient p2;
  p2.first_name = "C";
  p2.last_name = "D";

  int id1 = storage.AddPatient(p1);
  int id2 = storage.AddPatient(p2);
  EXPECT_GT(id2, id1);
}

// ==================== GetPatient ====================

UTEST(PatientStorage, GetPatientByIdSuccess) {
  auto& storage = EPIC::Storage::Instance();

  EPIC::Patient p;
  p.first_name = "Иван";
  p.last_name = "Сидоров";
  p.middle_name = "Петрович";
  p.birth_date = "1985-12-01";
  p.policy_number = "9876543210";
  p.phone = "+79009876543";

  int id = storage.AddPatient(p);

  auto found = storage.GetPatient(id);
  ASSERT_TRUE(found.has_value());
  EXPECT_EQ(found->id, id);
  EXPECT_EQ(found->first_name, "Иван");
  EXPECT_EQ(found->last_name, "Сидоров");
  EXPECT_EQ(found->middle_name, "Петрович");
  EXPECT_EQ(found->birth_date, "1985-12-01");
  EXPECT_EQ(found->policy_number, "9876543210");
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
  p.first_name = "Uniquepatientabc";
  p.last_name = "Testlastdef";
  p.middle_name = "Mid";

  storage.AddPatient(p);

  auto results = storage.FindPatientsByName("uniquepatientabc");
  ASSERT_GE(results.size(), 1u);
  EXPECT_EQ(results[0].first_name, "Uniquepatientabc");
}

UTEST(PatientStorage, FindPatientsByLastName) {
  auto& storage = EPIC::Storage::Instance();

  EPIC::Patient p;
  p.first_name = "X";
  p.last_name = "Rarenamelastxyz";
  p.middle_name = "";

  storage.AddPatient(p);

  auto results = storage.FindPatientsByName("rarenamelastxyz");
  ASSERT_GE(results.size(), 1u);
  EXPECT_EQ(results[0].last_name, "Rarenamelastxyz");
}

UTEST(PatientStorage, FindPatientsByMiddleName) {
  auto& storage = EPIC::Storage::Instance();

  EPIC::Patient p;
  p.first_name = "Y";
  p.last_name = "Z";
  p.middle_name = "Raremiddlexyz";

  storage.AddPatient(p);

  auto results = storage.FindPatientsByName("raremiddlexyz");
  ASSERT_GE(results.size(), 1u);
  EXPECT_EQ(results[0].middle_name, "Raremiddlexyz");
}

UTEST(PatientStorage, FindPatientsByNameNoMatch) {
  auto& storage = EPIC::Storage::Instance();

  auto results = storage.FindPatientsByName("zzz_patient_no_match_zzz");
  EXPECT_TRUE(results.empty());
}
