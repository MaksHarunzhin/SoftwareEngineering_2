#include <userver/utest/utest.hpp>

#include "../Storage.hpp"

// ==================== AddUser ====================

UTEST(UserStorage, AddUserReturnsPositiveId) {
  auto& storage = EPIC::Storage::Instance();

  EPIC::User u;
  u.login = "ut_add_1";
  u.password_hash = "pass";
  u.first_name = "John";
  u.last_name = "Doe";
  u.role = "doctor";

  int id = storage.AddUser(u);
  EXPECT_GT(id, 0);
}

UTEST(UserStorage, AddUserIdsIncrement) {
  auto& storage = EPIC::Storage::Instance();

  EPIC::User u1;
  u1.login = "ut_inc_1";
  u1.password_hash = "p1";
  u1.first_name = "A";
  u1.last_name = "B";
  u1.role = "doctor";

  EPIC::User u2;
  u2.login = "ut_inc_2";
  u2.password_hash = "p2";
  u2.first_name = "C";
  u2.last_name = "D";
  u2.role = "nurse";

  int id1 = storage.AddUser(u1);
  int id2 = storage.AddUser(u2);
  EXPECT_GT(id2, id1);
}

// ==================== FindUserByLogin ====================

UTEST(UserStorage, FindUserByLoginSuccess) {
  auto& storage = EPIC::Storage::Instance();

  EPIC::User u;
  u.login = "ut_find_login";
  u.password_hash = "secret";
  u.first_name = "Alice";
  u.last_name = "Wonder";
  u.role = "admin";

  storage.AddUser(u);

  auto found = storage.FindUserByLogin("ut_find_login");
  ASSERT_TRUE(found.has_value());
  EXPECT_EQ(found->login, "ut_find_login");
  EXPECT_EQ(found->first_name, "Alice");
  EXPECT_EQ(found->last_name, "Wonder");
  EXPECT_EQ(found->role, "admin");
}

UTEST(UserStorage, FindUserByLoginNotFound) {
  auto& storage = EPIC::Storage::Instance();

  auto found = storage.FindUserByLogin("ut_nonexistent_xyz");
  EXPECT_FALSE(found.has_value());
}

// ==================== GetUser ====================

UTEST(UserStorage, GetUserByIdSuccess) {
  auto& storage = EPIC::Storage::Instance();

  EPIC::User u;
  u.login = "ut_getbyid";
  u.password_hash = "pwd";
  u.first_name = "Bob";
  u.last_name = "Builder";
  u.role = "doctor";

  int id = storage.AddUser(u);

  auto found = storage.GetUser(id);
  ASSERT_TRUE(found.has_value());
  EXPECT_EQ(found->id, id);
  EXPECT_EQ(found->login, "ut_getbyid");
}

UTEST(UserStorage, GetUserByIdNotFound) {
  auto& storage = EPIC::Storage::Instance();

  auto found = storage.GetUser(999999);
  EXPECT_FALSE(found.has_value());
}

// ==================== FindUsersByName ====================

UTEST(UserStorage, FindUsersByNameCaseInsensitive) {
  auto& storage = EPIC::Storage::Instance();

  EPIC::User u;
  u.login = "ut_namesearch";
  u.password_hash = "pwd";
  u.first_name = "Uniquenamexyz";
  u.last_name = "Testovich";
  u.role = "nurse";

  storage.AddUser(u);

  auto results = storage.FindUsersByName("uniquenamexyz");
  ASSERT_GE(results.size(), 1u);
  EXPECT_EQ(results[0].first_name, "Uniquenamexyz");
}

UTEST(UserStorage, FindUsersByNameNoMatch) {
  auto& storage = EPIC::Storage::Instance();

  auto results = storage.FindUsersByName("zzz_no_match_zzz");
  EXPECT_TRUE(results.empty());
}

// ==================== Sessions ====================

UTEST(UserSession, CreateSessionReturnsToken) {
  auto& storage = EPIC::Storage::Instance();

  EPIC::User u;
  u.login = "ut_session_user";
  u.password_hash = "pwd";
  u.first_name = "S";
  u.last_name = "U";
  u.role = "doctor";

  int uid = storage.AddUser(u);
  std::string token = storage.CreateSession(uid);

  EXPECT_FALSE(token.empty());
}

UTEST(UserSession, ValidateSessionSuccess) {
  auto& storage = EPIC::Storage::Instance();

  EPIC::User u;
  u.login = "ut_validate_user";
  u.password_hash = "pwd";
  u.first_name = "V";
  u.last_name = "U";
  u.role = "admin";

  int uid = storage.AddUser(u);
  std::string token = storage.CreateSession(uid);

  auto result = storage.ValidateSession(token);
  ASSERT_TRUE(result.has_value());
  EXPECT_EQ(*result, uid);
}

UTEST(UserSession, ValidateSessionInvalidToken) {
  auto& storage = EPIC::Storage::Instance();

  auto result = storage.ValidateSession("invalid_token_xyz");
  EXPECT_FALSE(result.has_value());
}

UTEST(UserSession, DeleteSessionInvalidatesToken) {
  auto& storage = EPIC::Storage::Instance();

  EPIC::User u;
  u.login = "ut_delete_session";
  u.password_hash = "pwd";
  u.first_name = "D";
  u.last_name = "S";
  u.role = "nurse";

  int uid = storage.AddUser(u);
  std::string token = storage.CreateSession(uid);

  // Token is valid before deletion
  ASSERT_TRUE(storage.ValidateSession(token).has_value());

  storage.DeleteSession(token);

  // Token is invalid after deletion
  EXPECT_FALSE(storage.ValidateSession(token).has_value());
}

UTEST(UserSession, TwoSessionsAreIndependent) {
  auto& storage = EPIC::Storage::Instance();

  EPIC::User u;
  u.login = "ut_two_sessions";
  u.password_hash = "pwd";
  u.first_name = "T";
  u.last_name = "S";
  u.role = "doctor";

  int uid = storage.AddUser(u);
  std::string token1 = storage.CreateSession(uid);
  std::string token2 = storage.CreateSession(uid);

  EXPECT_NE(token1, token2);

  // Deleting one session doesn't affect the other
  storage.DeleteSession(token1);
  EXPECT_FALSE(storage.ValidateSession(token1).has_value());
  EXPECT_TRUE(storage.ValidateSession(token2).has_value());
}
