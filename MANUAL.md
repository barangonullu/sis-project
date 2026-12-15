# User Manual

The Student Information System stores student records (ID, name, surname, department, email) in PostgreSQL. It is used from the command line through the `./sis` wrapper, and its containers are managed with the scripts in `scripts/`.

## Starting and stopping
| Command | Description |
|---------|-------------|
| `./scripts/start.sh` | Start everything. Safe to run more than once. |
| `./scripts/status.sh` | Show the status of the containers, network, volume and image. |
| `./scripts/stop.sh` | Stop and remove the containers and network. Student data is kept. |
| `./scripts/reset.sh` | Remove the containers, network **and all student data**. Asks for confirmation. |
| `./scripts/reset.sh --force` | Same, without asking. |
| `./scripts/push.sh <version>` | Build the image and push `<version>` (for example `v1.0`) and `latest` to Docker Hub. Requires `docker login`. |

## Commands
All commands run as `./sis <command> [options]`. The database must be running (`./scripts/start.sh`).

### add
Adds a new student. All options are required.
```
./sis add --id <id> --name <name> --surname <surname> --dept <department> --email <email>
```
```bash
./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
```
```
Student 1001 added.
```

### list
Lists all students ordered by ID.
```bash
./sis list
```
```
ID      NAME            SURNAME         DEPT        EMAIL
1001    Ali             Yilmaz          CSE         ali@school.edu
```
With no records the output is `No students found.`

### update
Changes the given fields of a student. `--id` is required, together with at least one of `--name`, `--surname`, `--dept`, `--email`. Fields that are not given stay unchanged.
```
./sis update --id <id> [--name <name>] [--surname <surname>] [--dept <department>] [--email <email>]
```
```bash
./sis update --id 1001 --email ali.yilmaz@school.edu
```
```
Student 1001 updated.
```

### delete
Deletes a student by ID.
```bash
./sis delete --id 1001
```
```
Student 1001 deleted.
```

### help
Shows the usage. Running `./sis` with no command does the same.
```bash
./sis help
```

## Validation rules
Input is checked before the database is contacted.

| Field | Rule |
|-------|------|
| ID | A positive whole number. Must be unique. |
| Name, surname, department | Must not be empty. At most 50 characters. |
| Email | Must look like `name@domain.tld`. At most 100 characters. Must be unique. |

## Error messages and exit codes
Errors are printed to standard error as `Error: <message>`.

| Exit code | Meaning | Example messages |
|-----------|---------|------------------|
| 0 | Success | `Student 1001 added.` |
| 1 | Invalid input | `missing required option --surname` |
| | | `ID must be a number, got 'abc'` |
| | | `ID must be a positive number` |
| | | `name must not be empty` |
| | | `invalid email address 'not-an-email'` |
| | | `update needs at least one of --name, --surname, --dept, --email` |
| | | `unknown command 'remove'` |
| 1 | Rejected by the database | `a student with ID 1001 or email ali@school.edu already exists` |
| | | `email ali@school.edu is already used by another student` |
| | | `no student with ID 9999` |
| 1 | Missing configuration | `environment variable DB_HOST is not set` |
| 2 | Database unreachable | `cannot connect to the database: ...` |

If the database container is not running, `./sis` stops before starting the application and prints `[sis] Database is not running. Start it with: ./scripts/start.sh` (exit code 1).

## Transactions
Every change runs inside a database transaction. If a command fails, for example because of a duplicate ID or email, the transaction is rolled back and nothing is written.

## Logs
Operations and errors are appended to `logs/sis.log` in the project folder, with UTC timestamps:
```
2026-12-13T15:40:01Z [INFO] added student 1001
2026-12-13T15:41:12Z [ERROR] invalid input: ID must be a positive number
```
The `logs/` folder is ignored by Git.

## Data persistence
Student data is stored in the `sis-pgdata` Docker volume. It survives `./scripts/stop.sh` and container removal. Only `./scripts/reset.sh` deletes it.
