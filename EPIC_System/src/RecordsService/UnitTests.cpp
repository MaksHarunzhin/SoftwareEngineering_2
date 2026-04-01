#include <userver/utest/utest.hpp>

#include "../Storage.hpp"

// ==================== AddRecord ====================

UTEST(RecordStorage, AddRecordReturnsPositiveId) {
  auto& storage = EPIC::Storage::Instance();

  // Create patient and doctor first
  EPIC::Patient p;
  p.firstName = "RecP";
  p.lastName = "Test";
  int patientId = storage.AddPatient(p);

  EPIC::User doc;
  doc.login = "rt_doc_add";
  doc.passwordHash = "pwd";
  doc.firstName = "Doc";
  doc.lastName = "Test";
  doc.role = "doctor";
  int doctorId = storage.AddUser(doc);

  EPIC::MedicalRecord r;
  r.patientId = patientId;
  r.doctorId = doctorId;
  r.date = "2026-03-25";
  r.diagnosis = "ОРВИ";
  r.treatment = "Постельный режим";
  r.notes = "Повторный приём через 5 дней";

  int id = storage.AddRecord(r);
  EXPECT_GT(id, 0);
}

UTEST(RecordStorage, AddRecordIdsIncrement) {
  auto& storage = EPIC::Storage::Instance();

  EPIC::MedicalRecord r1;
  r1.patientId = 1;
  r1.doctorId = 1;
  r1.diagnosis = "Diagnosis 1";

  EPIC::MedicalRecord r2;
  r2.patientId = 1;
  r2.doctorId = 1;
  r2.diagnosis = "Diagnosis 2";

  int id1 = storage.AddRecord(r1);
  int id2 = storage.AddRecord(r2);
  EXPECT_GT(id2, id1);
}

// ==================== GetRecord ====================

UTEST(RecordStorage, GetRecordByIdSuccess) {
  auto& storage = EPIC::Storage::Instance();

  EPIC::Patient p;
  p.firstName = "RecGet";
  p.lastName = "Patient";
  int patientId = storage.AddPatient(p);

  EPIC::User doc;
  doc.login = "rt_doc_get";
  doc.passwordHash = "pwd";
  doc.firstName = "D";
  doc.lastName = "G";
  doc.role = "doctor";
  int doctorId = storage.AddUser(doc);

  EPIC::MedicalRecord r;
  r.patientId = patientId;
  r.doctorId = doctorId;
  r.date = "2026-01-10";
  r.diagnosis = "Грипп";
  r.treatment = "Антивирусные препараты";
  r.notes = "Больничный на 7 дней";

  int id = storage.AddRecord(r);

  auto found = storage.GetRecord(id);
  ASSERT_TRUE(found.has_value());
  EXPECT_EQ(found->id, id);
  EXPECT_EQ(found->patientId, patientId);
  EXPECT_EQ(found->doctorId, doctorId);
  EXPECT_EQ(found->date, "2026-01-10");
  EXPECT_EQ(found->diagnosis, "Грипп");
  EXPECT_EQ(found->treatment, "Антивирусные препараты");
  EXPECT_EQ(found->notes, "Больничный на 7 дней");
}

UTEST(RecordStorage, GetRecordByIdNotFound) {
  auto& storage = EPIC::Storage::Instance();

  auto found = storage.GetRecord(999999);
  EXPECT_FALSE(found.has_value());
}

// ==================== GetPatientRecords ====================

UTEST(RecordStorage, GetPatientRecordsReturnsAll) {
  auto& storage = EPIC::Storage::Instance();

  EPIC::Patient p;
  p.firstName = "MultiRec";
  p.lastName = "Patient";
  int patientId = storage.AddPatient(p);

  EPIC::MedicalRecord r1;
  r1.patientId = patientId;
  r1.doctorId = 1;
  r1.diagnosis = "Диагноз A";
  storage.AddRecord(r1);

  EPIC::MedicalRecord r2;
  r2.patientId = patientId;
  r2.doctorId = 1;
  r2.diagnosis = "Диагноз B";
  storage.AddRecord(r2);

  auto records = storage.GetPatientRecords(patientId);
  EXPECT_GE(records.size(), 2u);

  // Both records belong to the same patient
  for (const auto& rec : records) {
    EXPECT_EQ(rec.patientId, patientId);
  }
}

UTEST(RecordStorage, GetPatientRecordsEmpty) {
  auto& storage = EPIC::Storage::Instance();

  // Patient with no records
  EPIC::Patient p;
  p.firstName = "NoRec";
  p.lastName = "Patient";
  int patientId = storage.AddPatient(p);

  auto records = storage.GetPatientRecords(patientId);
  EXPECT_TRUE(records.empty());
}

UTEST(RecordStorage, RecordsBelongToCorrectPatient) {
  auto& storage = EPIC::Storage::Instance();

  EPIC::Patient p1;
  p1.firstName = "Pat1";
  p1.lastName = "Rec";
  int pid1 = storage.AddPatient(p1);

  EPIC::Patient p2;
  p2.firstName = "Pat2";
  p2.lastName = "Rec";
  int pid2 = storage.AddPatient(p2);

  EPIC::MedicalRecord r;
  r.patientId = pid1;
  r.doctorId = 1;
  r.diagnosis = "Only for patient 1";
  storage.AddRecord(r);

  auto recs1 = storage.GetPatientRecords(pid1);
  auto recs2 = storage.GetPatientRecords(pid2);

  EXPECT_GE(recs1.size(), 1u);
  EXPECT_TRUE(recs2.empty());
}
