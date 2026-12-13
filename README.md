# Student Information System

[![CI](https://github.com/beratcakgoz/student-information-system/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/beratcakgoz/student-information-system/actions/workflows/ci.yml)

## About the Project

This is my individual term project for the System Programming course. The project is a command-line student information system developed using C++ and PostgreSQL.

The application runs in Docker containers managed by Bash scripts without Docker Compose. Student records are stored in a persistent PostgreSQL database.

## Features

- Add, list, update and delete student records.
- Validate student IDs, required fields and email addresses.
- Support partial student information updates.
- Handle database operations using transactions.
- Reject duplicate student IDs.
- Provide meaningful error messages and exit codes.
- Record timestamped INFO and ERROR logs.
- Preserve student records after container removal.
- Automate Docker resource management using Bash.
- Execute automated unit and integration tests.

## Technologies

- Ubuntu
- C++17
- PostgreSQL
- libpqxx
- Docker Engine
- Bash
- CMake and CTest
- ShellCheck
- Git and GitHub
- GitHub Actions

## Project Structure

| Path | Description |
| --- | --- |
| src/ | C++ source files |
| include/ | C++ header files |
| scripts/ | Docker management and testing scripts |
| tests/ | Unit and integration tests |
| .github/workflows/ci.yml | Continuous integration workflow |
| sis | Command-line application wrapper |
| Dockerfile | Application image configuration |
| CMakeLists.txt | Build and test configuration |
| .env.example | Environment configuration template |
| INSTALL.md | Installation guide |
| MANUAL.md | User manual |

## Docker Architecture

The system consists of two containers connected through a dedicated Docker bridge network.

- Application container: C++ application and database client.
- Database container: Official PostgreSQL image.
- Network: Communication between application and database containers.
- Named volume: Persistent PostgreSQL data.
- Bind mount: Persistent application logs stored in logs/sis.log.

The PostgreSQL port is not published to the host.

## Getting Started

### Requirements

- Ubuntu or a compatible Linux environment
- Docker Engine
- Bash
- Git
- Internet access for initial image downloads

Clone the repository:

```bash
git clone https://github.com/beratcakgoz/student-information-system.git
cd student-information-system
```

Create the environment configuration:

```bash
cp .env.example .env
chmod 600 .env
```

Edit the .env file and replace the default PostgreSQL password with a secure password.

Start the system:

```bash
./scripts/start.sh
```

Display available commands:

```bash
./sis --help
```

## Usage

Add a student:

```bash
./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
```

List students:

```bash
./sis list
```

Update a student:

```bash
./sis update --id 1001 --email ali.yilmaz@school.edu
```

Delete a student:

```bash
./sis delete --id 1001
```

## Bash Scripts

| Command | Description |
| --- | --- |
| ./scripts/start.sh | Build the application and start the system |
| ./scripts/start.sh --no-build | Start using an existing local image |
| ./scripts/status.sh | Display Docker resource status |
| ./scripts/stop.sh | Stop the system while preserving database data |
| ./scripts/reset.sh | Remove system resources and database data after confirmation |
| ./scripts/test.sh | Run automated unit and integration tests |
| ./scripts/push.sh USERNAME TAG | Publish application images to Docker Hub |

## Docker Hub

Repository: [beratcakgoz/sis-project-app](https://hub.docker.com/r/beratcakgoz/sis-project-app)

The release image uses the v1.0 and latest tags.

```bash
docker pull beratcakgoz/sis-project-app:v1.0
```

See [INSTALL.md](INSTALL.md) for instructions on running the system using the published image.

## Automated Testing

The project contains 24 automated tests.

| Test category | Number of tests |
| --- | ---: |
| Unit tests | 14 |
| Integration tests | 10 |
| Total | 24 |

The tests cover CLI parsing, input validation, database connectivity, CRUD operations and transaction rollback.

Run all tests:

```bash
./scripts/test.sh
```

Integration tests use isolated Docker resources and do not modify the application's database.

## Continuous Integration

GitHub Actions automatically validates Bash syntax, runs ShellCheck, builds the application image and executes the automated tests.

The workflow runs on pushes and pull requests targeting main and develop.

[GitHub Actions](https://github.com/beratcakgoz/student-information-system/actions)

## Documentation

- [Installation Guide](INSTALL.md)
- [User Manual](MANUAL.md)
- [Project Wiki](https://github.com/beratcakgoz/student-information-system/wiki)
- [Project Board](https://github.com/users/beratcakgoz/projects/1)

## Project Development

- Week 1: Setup and planning
- Week 2: Docker and Bash infrastructure
- Week 3: Application development, testing, CI and documentation

Development is organized using GitHub issues, feature branches, pull requests, milestones and a project board.

## References

- [Docker Documentation](https://docs.docker.com/)
- [PostgreSQL Documentation](https://www.postgresql.org/docs/)
- [PostgreSQL Docker Official Image](https://hub.docker.com/_/postgres)
- [libpqxx](https://github.com/jtv/libpqxx)
- [CMake Documentation](https://cmake.org/documentation/)
- [CTest Documentation](https://cmake.org/cmake/help/latest/manual/ctest.1.html)
- [ShellCheck](https://www.shellcheck.net/)
- [GitHub Actions Documentation](https://docs.github.com/en/actions)

## License

This project is licensed under the [MIT License](LICENSE).
