# Installation Guide

## 1. System Requirements

The application requires a Linux environment with Docker Engine, Bash and Git.

The C++ compiler, CMake and libpqxx are installed inside the application image. Installing these dependencies directly on the host is not required.

Docker Compose is not required.

## 2. Install Docker and Git

Follow the official Docker Engine installation instructions for Ubuntu:

https://docs.docker.com/engine/install/ubuntu/

Install Git if it is not already available:

```bash
sudo apt update
sudo apt install -y git
```

Verify the Docker installation:

```bash
docker --version
docker info
docker run --rm hello-world
```

The current user must have permission to access the Docker daemon. Follow Docker's official post-installation instructions if access is denied:

https://docs.docker.com/engine/install/linux-postinstall/

Membership in the docker group grants root-level privileges.

## 3. Clone the Repository

```bash
git clone https://github.com/beratcakgoz/student-information-system.git
cd student-information-system
```

Run the following commands from the project root.

## 4. Configure Environment Variables

Create a local environment file:

```bash
cp .env.example .env
chmod 600 .env
nano .env
```

Replace change_me with a secure PostgreSQL password.

The available configuration variables are:

| Variable | Default value | Purpose |
| --- | --- | --- |
| POSTGRES_IMAGE | postgres:latest | PostgreSQL image |
| POSTGRES_DB | sis_db | Database name |
| POSTGRES_USER | sis_user | Database username |
| POSTGRES_PASSWORD | change_me | Database password |
| DOCKER_NETWORK | sis-network | Docker bridge network |
| DOCKER_VOLUME | sis-postgres-data | Database storage |
| DB_CONTAINER | sis-db | Database container name |
| APP_CONTAINER | sis-app | Application container name |
| APP_IMAGE | sis-project-app:latest | Application image |

Do not commit the .env file or share its contents.

PostgreSQL initialization variables are applied when a new database is initialized. Changing the password in .env does not automatically change an existing database user's password.

## 5. Installation from Source

Start the application:

```bash
./scripts/start.sh
```

The startup script performs the following operations:

1. Creates the Docker network and named volume if necessary.
2. Creates or starts the PostgreSQL container.
3. Waits for PostgreSQL readiness.
4. Builds the C++ application image if a new application container is needed.
5. Creates and starts the application container.
6. Initializes the database schema.

Check the system:

```bash
./scripts/status.sh
./sis --help
./sis list
```

Both containers should be running. A newly initialized database contains no student records.

## 6. Installation Using Docker Hub

The published release image allows the application to run without compiling the C++ source code locally.

Complete the repository and environment configuration steps first.

Pull the application and PostgreSQL images:

```bash
docker pull beratcakgoz/sis-project-app:v1.0
docker pull postgres:latest
```

Update APP_IMAGE in .env:

```text
APP_IMAGE=beratcakgoz/sis-project-app:v1.0
```

If the system is already running, stop it before switching images:

```bash
./scripts/stop.sh
```

Start the system using the downloaded image:

```bash
./scripts/start.sh --no-build
```

Verify the installation:

```bash
./scripts/status.sh
./sis --help
./sis list
```

The application requires a PostgreSQL connection for database operations. Running the application image alone without database configuration is not sufficient.

The latest tag is also available for the published release.

## 7. Running Automated Tests

Install ShellCheck if necessary:

```bash
sudo apt install -y shellcheck
```

Validate the Bash scripts:

```bash
shellcheck scripts/*.sh sis
```

Run the automated test suite:

```bash
./scripts/test.sh
```

Expected results:

- 14 successful unit tests.
- 10 successful integration tests.
- Temporary Docker test resources removed after execution.

The test script uses a separate PostgreSQL database, container, network and volume.

## 8. Stopping and Restarting

Stop the system:

```bash
./scripts/stop.sh
```

Check its status:

```bash
./scripts/status.sh
```

Restart without rebuilding when the required application image is already available:

```bash
./scripts/start.sh --no-build
```

To rebuild the application after source code changes, stop the system and run the normal startup command:

```bash
./scripts/stop.sh
./scripts/start.sh
```

Database records are preserved during normal shutdown and restart.

## 9. Database Storage

PostgreSQL data is stored in the named Docker volume configured in .env.

The project uses the official PostgreSQL latest image and mounts the volume at /var/lib/postgresql.

Do not upgrade PostgreSQL to a different major version using an existing data volume without an appropriate backup and migration procedure.

Application logs are stored in logs/sis.log on the host.

## 10. Resetting the Installation

Warning: resetting permanently removes the database volume and its student records.

Only reset when the existing database is no longer needed or has been backed up.

```bash
./scripts/reset.sh
```

Type yes to confirm.

The script also supports the explicit --yes option for non-interactive execution.

The reset operation does not remove application images or host log files.

## 11. Troubleshooting

| Problem | Solution |
| --- | --- |
| Docker is not installed | Install Docker Engine |
| Cannot connect to Docker daemon | Check the Docker service and user permissions |
| .env file not found | Create .env from .env.example |
| Application is not running | Run the startup script |
| PostgreSQL is not ready | Check database container logs |
| Database authentication fails | Verify the database configuration and existing credentials |
| Application image not found | Build the image or pull the configured image |
| Source changes are not visible | Stop the system and rebuild the application |
| Cannot write application logs | Check ownership and permissions of the logs directory |

Useful diagnostic commands with the default container names:

```bash
docker ps -a
docker logs sis-db
./scripts/status.sh
tail -n 20 logs/sis.log
```

For application installation and runtime issues, check the terminal error messages before attempting a reset.
