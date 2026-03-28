# Epic Medical System

REST API сервис для медицинской информационной системы. Реализует управление пользователями (врачи, медсёстры, администраторы), пациентами и медицинскими записями. Написан на C++ с использованием фреймворка [userver](https://userver.tech).

## Запуск

```bash
docker-compose build   # собрать образ
docker-compose up      # запустить сервис
```

Или одной командой:

```bash
docker-compose up --build
```

Сервис будет доступен на `http://localhost:8080`.

### Через Docker Hub

```bash
docker run -p 8080:8080 ваш_username/epic-system:1.0
```

---

## Примеры использования API

> Все эндпоинты кроме `/api/v1/auth/register` и `/api/v1/auth/login` требуют заголовок `Authorization: Bearer <TOKEN>`.

### Auth

#### Регистрация пользователя

```bash
curl -s -X POST http://localhost:8080/api/v1/auth/register \
  -H "Content-Type: application/json" \
  -d '{"login":"dr.smith","password":"secret123","first_name":"John","last_name":"Smith","role":"doctor"}'
```

```json
{"id": 1, "login": "dr.smith"}
```

Возможные ошибки: `400` (пустой логин/пароль), `409` (логин уже занят).

---

#### Вход в систему

```bash
curl -s -X POST http://localhost:8080/api/v1/auth/login \
  -H "Content-Type: application/json" \
  -d '{"login":"dr.smith","password":"secret123"}'
```

```json
{"token": "a1b2c3d4e5f6a1b2c3d4e5f6a1b2c3d4", "user_id": 1, "role": "doctor"}
```

Возможные ошибки: `401` (неверный логин или пароль).

---

#### Выход из системы

```bash
curl -s -X POST http://localhost:8080/api/v1/auth/logout \
  -H "Authorization: Bearer a1b2c3d4e5f6a1b2c3d4e5f6a1b2c3d4"
```

```json
{"message": "Logged out"}
```

---

### Users

#### Поиск по логину

```bash
curl -s "http://localhost:8080/api/v1/users?login=dr.smith" \
  -H "Authorization: Bearer <TOKEN>"
```

```json
{"id": 1, "login": "dr.smith", "first_name": "John", "last_name": "Smith", "role": "doctor"}
```

Возможные ошибки: `404` (пользователь не найден).

---

#### Поиск по имени/фамилии

```bash
curl -s "http://localhost:8080/api/v1/users?name=John" \
  -H "Authorization: Bearer <TOKEN>"
```

```json
[{"id": 1, "login": "dr.smith", "first_name": "John", "last_name": "Smith", "role": "doctor"}]
```

Возможные ошибки: `400` (не указан ни `login`, ни `name`), `401` (не авторизован).

---

### Patients

#### Регистрация пациента

```bash
curl -s -X POST http://localhost:8080/api/v1/patients \
  -H "Authorization: Bearer <TOKEN>" \
  -H "Content-Type: application/json" \
  -d '{"first_name":"Alice","last_name":"Johnson","middle_name":"Marie","birth_date":"1990-05-15","policy_number":"1234567890123456","phone":"+79001234567"}'
```

```json
{"id": 1, "first_name": "Alice", "last_name": "Johnson", "middle_name": "Marie", "birth_date": "1990-05-15", "policy_number": "1234567890123456", "phone": "+79001234567"}
```

Возможные ошибки: `400` (не указаны `first_name` или `last_name`).

---

#### Поиск пациентов по ФИО

```bash
curl -s "http://localhost:8080/api/v1/patients?name=Johnson" \
  -H "Authorization: Bearer <TOKEN>"
```

```json
[{"id": 1, "first_name": "Alice", "last_name": "Johnson", ...}]
```

---

#### Получение пациента по ID

```bash
curl -s http://localhost:8080/api/v1/patients/1 \
  -H "Authorization: Bearer <TOKEN>"
```

```json
{"id": 1, "first_name": "Alice", "last_name": "Johnson", "middle_name": "Marie", "birth_date": "1990-05-15", "policy_number": "1234567890123456", "phone": "+79001234567"}
```

Возможные ошибки: `404` (пациент не найден).

---

### Records

#### Создание медицинской записи

```bash
curl -s -X POST http://localhost:8080/api/v1/records \
  -H "Authorization: Bearer <TOKEN>" \
  -H "Content-Type: application/json" \
  -d '{"patient_id":1,"date":"2026-03-25","diagnosis":"Flu","treatment":"Bed rest, plenty of fluids","notes":"Follow-up in 5 days"}'
```

```json
{"id": 1, "patient_id": 1, "doctor_id": 1, "date": "2026-03-25", "diagnosis": "Flu", "treatment": "Bed rest, plenty of fluids", "notes": "Follow-up in 5 days"}
```

Возможные ошибки: `400` (не указаны `patient_id` или `diagnosis`), `404` (пациент не найден).

---

#### Получение записей пациента

```bash
curl -s "http://localhost:8080/api/v1/records?patient_id=1" \
  -H "Authorization: Bearer <TOKEN>"
```

```json
[{"id": 1, "patient_id": 1, "doctor_id": 1, "date": "2026-03-25", "diagnosis": "Flu", ...}]
```

---

#### Получение записи по ID

```bash
curl -s http://localhost:8080/api/v1/records/1 \
  -H "Authorization: Bearer <TOKEN>"
```

```json
{"id": 1, "patient_id": 1, "doctor_id": 1, "date": "2026-03-25", "diagnosis": "Flu", "treatment": "Bed rest, plenty of fluids", "notes": "Follow-up in 5 days"}
```

Возможные ошибки: `404` (запись не найдена).

---

#### Получение всех записей пациента

```bash
curl -s http://localhost:8080/api/v1/patients/1/records \
  -H "Authorization: Bearer <TOKEN>"
```

```json
[{"id": 1, "patient_id": 1, "doctor_id": 1, ...}]
```

---

#### Добавление записи к пациенту

```bash
curl -s -X POST http://localhost:8080/api/v1/patients/1/records \
  -H "Authorization: Bearer <TOKEN>" \
  -H "Content-Type: application/json" \
  -d '{"date":"2026-03-25","diagnosis":"Hypertension","treatment":"Antihypertensive medication","notes":"Sick leave for 7 days"}'
```

```json
{"id": 2, "patient_id": 1, "doctor_id": 1, "date": "2026-03-25", "diagnosis": "Hypertension", "treatment": "Antihypertensive medication", "notes": "Sick leave for 7 days"}
```

Возможные ошибки: `400` (не указан `diagnosis`), `404` (пациент не найден).

---

## Юнит-тесты

### Запуск

```bash
cmake -B build -S . && cmake --build build --parallel
./build/EPIC_System_unittest
```

Запуск конкретной группы:

```bash
./build/EPIC_System_unittest --gtest_filter="UserStorage.*"
./build/EPIC_System_unittest --gtest_filter="UserSession.*"
./build/EPIC_System_unittest --gtest_filter="PatientStorage.*"
./build/EPIC_System_unittest --gtest_filter="RecordStorage.*"
```

### Состав тестов

#### UserStorage (`src/UserService/UnitTests.cpp`)

| Тест | Что проверяет |
|---|---|
| `AddUserReturnsPositiveId` | `AddUser` возвращает положительный ID |
| `AddUserIdsIncrement` | ID пользователей автоинкрементируются |
| `FindUserByLoginSuccess` | Поиск существующего пользователя по логину |
| `FindUserByLoginNotFound` | Поиск несуществующего логина возвращает `nullopt` |
| `GetUserByIdSuccess` | Получение пользователя по ID, проверка всех полей |
| `GetUserByIdNotFound` | Несуществующий ID возвращает `nullopt` |
| `FindUsersByNameCaseInsensitive` | Поиск по имени регистронезависим |
| `FindUsersByNameNoMatch` | Поиск без совпадений возвращает пустой список |

#### UserSession (`src/UserService/UnitTests.cpp`)

| Тест | Что проверяет |
|---|---|
| `CreateSessionReturnsToken` | `CreateSession` возвращает непустой токен |
| `ValidateSessionSuccess` | Валидный токен возвращает корректный user_id |
| `ValidateSessionInvalidToken` | Невалидный токен возвращает `nullopt` |
| `DeleteSessionInvalidatesToken` | После `DeleteSession` токен становится невалидным |
| `TwoSessionsAreIndependent` | Удаление одной сессии не влияет на другую |

#### PatientStorage (`src/PatientService/UnitTests.cpp`)

| Тест | Что проверяет |
|---|---|
| `AddPatientReturnsPositiveId` | `AddPatient` возвращает положительный ID |
| `AddPatientIdsIncrement` | ID пациентов автоинкрементируются |
| `GetPatientByIdSuccess` | Получение пациента по ID, проверка всех полей |
| `GetPatientByIdNotFound` | Несуществующий ID возвращает `nullopt` |
| `FindPatientsByNameCaseInsensitive` | Поиск по имени регистронезависим |
| `FindPatientsByLastName` | Поиск по фамилии |
| `FindPatientsByMiddleName` | Поиск по отчеству |
| `FindPatientsByNameNoMatch` | Поиск без совпадений возвращает пустой список |

#### RecordStorage (`src/RecordsService/UnitTests.cpp`)

| Тест | Что проверяет |
|---|---|
| `AddRecordReturnsPositiveId` | `AddRecord` возвращает положительный ID |
| `AddRecordIdsIncrement` | ID записей автоинкрементируются |
| `GetRecordByIdSuccess` | Получение записи по ID, проверка всех полей |
| `GetRecordByIdNotFound` | Несуществующий ID возвращает `nullopt` |
| `GetPatientRecordsReturnsAll` | Возвращает все записи пациента |
| `GetPatientRecordsEmpty` | Для пациента без записей возвращает пустой список |
| `RecordsBelongToCorrectPatient` | Записи одного пациента не попадают в список другого |
