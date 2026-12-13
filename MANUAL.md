# User Manual

## 1. Introduction

Student Information System is a command-line application for managing student records in a PostgreSQL database.

The application supports creating, listing, updating and deleting student information.

All commands in this manual are executed from the project root directory.

## 2. Starting the Application

```bash
./scripts/start.sh
```

Check the system status:

```bash
./scripts/status.sh
```

The application and database containers must be running before student operations can be performed.

## 3. Available Commands

Display the application help:

```bash
./sis --help
```

| Command | Description |
| --- | --- |
| init | Initialize and verify the database |
| add | Add a new student |
| list | Display student records |
| update | Update an existing student |
| delete | Delete an existing student |
| --help | Display command usage |

The startup script initializes the database automatically. The init command can also be executed manually.

```bash
./sis init
```

## 4. Student Information

Each student record contains the following fields:

| Field | Option | Description |
| --- | --- | --- |
| Student ID | --id | Unique positive integer |
| Name | --name | Student's first name |
| Surname | --surname | Student's surname |
| Department | --dept | Academic department |
| Email | --email | Student's email address |

All five fields are required when adding a student.

## 5. Adding Students

Add a student:

```bash
./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
```

Add another student:

```bash
./sis add --id 1002 --name Ayse --surname Kaya --dept EEE --email ayse@school.edu
```

Expected success message:

```text
Student added successfully.
```

Use quotation marks for values containing spaces:

```bash
./sis add --id 1003 --name "Mehmet Ali" --surname Demir --dept "Computer Engineering" --email mehmet@school.edu
```

Student IDs must be unique.

## 6. Listing Students

```bash
./sis list
```

The application displays student records ordered by student ID.

The output contains ID, name, surname, department and email columns.

If no records exist, the application displays:

```text
No students found.
```

## 7. Updating Students

A student ID is required for every update. At least one other field must be provided.

Update an email address:

```bash
./sis update --id 1001 --email ali.yilmaz@school.edu
```

Update multiple fields:

```bash
./sis update --id 1002 --dept CSE --email ayse.kaya@school.edu
```

Expected success message:

```text
Student updated successfully.
```

Fields that are not specified remain unchanged.

Student IDs cannot be changed using the update command.

## 8. Deleting Students

Delete a student by ID:

```bash
./sis delete --id 1003
```

Expected success message:

```text
Student deleted successfully.
```

Deletion permanently removes the selected student record.

The application reports an error if the student does not exist.

## 9. Input Validation

The application validates commands and student information before performing database operations.

Validation rules include:

- Student IDs must be positive integers within the supported integer range.
- Student IDs must be unique.
- Required fields cannot be omitted.
- Text fields cannot be empty or contain ASCII control characters.
- Email addresses must match the supported email format.
- Updates must contain at least one field to modify.
- Unknown commands and invalid options are rejected.
- Duplicate options are rejected.

Email validation checks the format of an address. It does not verify mailbox ownership or existence.

Example of an invalid ID:

```bash
./sis delete --id -1
```

Expected error message:

```text
Student ID must be a positive integer.
```

## 10. Error Handling

| Error | Meaning |
| --- | --- |
| Student ID already exists. | The supplied ID belongs to another record |
| Student ID must be a positive integer. | The supplied ID is invalid |
| Invalid email address. | The email format is invalid |
| Student not found. | No student exists with the supplied ID |
| Unknown command. | The command is unsupported |
| Required option missing. | A mandatory field was omitted |
| Unable to connect to the database. | The application cannot connect to PostgreSQL |
| Application is not running. | The application container must be started |

Application commands return exit code 0 on success and 1 for handled application errors.

Check the exit code immediately after executing a command:

```bash
echo $?
```

Docker or system-level failures may return other nonzero exit codes.

## 11. Application Logging

The application produces timestamped INFO and ERROR messages.

Example:

```text
[YYYY-MM-DD HH:MM:SS UTC] [INFO] Student creation completed.
```

The persistent log file is located at:

```text
logs/sis.log
```

Display recent log entries:

```bash
tail -n 20 logs/sis.log
```

Display error messages:

```bash
grep -F '[ERROR]' logs/sis.log
```

Application logs are preserved when containers are removed or restarted.

## 12. System Management

Display system status:

```bash
./scripts/status.sh
```

Stop the system:

```bash
./scripts/stop.sh
```

Restart the system:

```bash
./scripts/start.sh
```

Use an existing local image without rebuilding:

```bash
./scripts/start.sh --no-build
```

The stop script removes containers and the network while preserving the database volume.

## 13. Data Persistence and Reset

Student records remain available after a normal system shutdown and restart.

To permanently remove the database and all student records:

```bash
./scripts/reset.sh
```

The script requires confirmation.

Do not execute a reset if the existing student records are still needed.

## 14. Automated Tests

Run the automated test suite:

```bash
./scripts/test.sh
```

The test suite contains 14 unit tests and 10 PostgreSQL integration tests.

Tests run independently from the application's database.

## 15. Publishing the Application Image

This operation is intended for the project maintainer.

Build the current application image:

```bash
./scripts/stop.sh
./scripts/start.sh
```

Authenticate with Docker Hub:

```bash
docker login
```

Publish the release image:

```bash
./scripts/push.sh beratcakgoz v1.0
```

The script publishes both v1.0 and latest tags.

Log out after publishing:

```bash
docker logout
```
