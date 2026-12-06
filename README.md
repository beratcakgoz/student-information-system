# Student Information System

## About the Project

This is my individual term project for the System Programming course. The goal is to develop a command-line student information system using C++ and PostgreSQL. The application runs in Docker containers managed by Bash scripts without Docker Compose.

## Planned Features

- Add new students.
- List student records.
- Update student information.
- Delete student records.
- Handle errors and validate user input.
- Manage database transactions and logs.

## Technologies

- Ubuntu
- C++17
- PostgreSQL
- libpqxx
- Docker
- Bash
- CMake
- Git and GitHub

## Project Structure

- `src/` - C++ source files
- `include/` - Header files
- `scripts/` - Bash scripts
- `tests/` - Test files
- `Dockerfile` - Application image configuration
- `CMakeLists.txt` - C++ build configuration
- `.env.example` - Environment variable template

## Docker Hub

The initial application image is publicly available on Docker Hub.

Repository: [beratcakgoz/sis-project-app](https://hub.docker.com/r/beratcakgoz/sis-project-app)

Pull the application image:

```bash
docker pull beratcakgoz/sis-project-app:latest
```

Run the initial application image:

```bash
docker run --rm beratcakgoz/sis-project-app:latest
```

The current image runs the initial C++ application. Database connectivity and CRUD operations will be implemented in Week 3.

## Getting Started

### Requirements

- Ubuntu or a compatible Linux environment
- Docker Engine
- Bash
- Git

### Environment Configuration

Clone the repository and enter the project directory:

```bash
git clone -b develop https://github.com/beratcakgoz/student-information-system.git
cd student-information-system
```

Create the environment configuration file:

```bash
cp .env.example .env
chmod 600 .env
```

Edit the `.env` file and replace the default PostgreSQL password with a secure password before starting the system.

The `.env` file contains local configuration and must not be committed to GitHub.

### Start the System

```bash
./scripts/start.sh
```

The startup script creates the Docker network and volume, starts PostgreSQL, waits for database readiness, builds the C++ application image and runs the application container.

### Check System Status

```bash
./scripts/status.sh
```

This script displays the status of the application container, database container, network and volume.

### Stop the System

```bash
./scripts/stop.sh
```

The shutdown script stops and removes the application and database containers and removes the Docker network. Database data is preserved in the named Docker volume.

## Docker Architecture

- Application container: Custom C++ application image
- Database container: Official PostgreSQL image
- Network: Private Docker bridge network
- Storage: Named Docker volume for database persistence
- Orchestration: Bash scripts

## Verification

The following checks have been completed:

- C++ application build and execution
- Docker image build
- PostgreSQL startup and readiness
- Container and network reuse
- Container communication
- Database persistence
- Repeated startup and shutdown
- Startup failure cleanup
- Bash syntax and ShellCheck
- Docker Hub image publishing and anonymous pull

## Project Plan

- Week 1: Setup and planning
- Week 2: Docker and Bash
- Week 3: Application development, testing and documentation

## Project Status

The project is currently in the Docker and Bash orchestration stage. The container infrastructure, orchestration scripts and initial Docker Hub image are ready. Full C++ application development, PostgreSQL integration, CRUD operations and automated application tests are planned for Week 3.

## License

This project is licensed under the MIT License.
