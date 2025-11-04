#include <SD.h>
#include <SPI.h>
#include "sqlite3.h"

#define SD_CS_PIN 5

static const char init_sql[] PROGMEM = R"(

  -- roadsign_schema.sql

PRAGMA foreign_keys = ON;

-- 1. routes: metadata for each saved route
CREATE TABLE IF NOT EXISTS routes (
    id           INTEGER PRIMARY KEY AUTOINCREMENT,
    name         TEXT    NOT NULL,
    description  TEXT,
    created_at   TEXT    DEFAULT (datetime('now'))
);

CREATE TABLE road_signs (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    route_id INTEGER,
    latitude REAL,
    longitude REAL,
    course_min REAL,
    course_max REAL,
    message TEXT,
    image_path TEXT
);


-- 2. route_points: GPS samples ~every 5 m along a route
CREATE TABLE IF NOT EXISTS route_points (
    id                 INTEGER PRIMARY KEY AUTOINCREMENT,
    route_id           INTEGER NOT NULL,
    sequence           INTEGER NOT NULL,       -- 0,1,2... order index
    latitude           REAL    NOT NULL,
    longitude          REAL    NOT NULL,
    distance_from_start REAL,                  -- cumulative meters
    FOREIGN KEY (route_id) REFERENCES routes(id) ON DELETE CASCADE,
    UNIQUE(route_id, sequence)
);

-- 3. signposts: roadsign locations tied to a route
CREATE TABLE IF NOT EXISTS signposts (
    id             INTEGER PRIMARY KEY AUTOINCREMENT,
    route_id       INTEGER NOT NULL,
    name           TEXT    NOT NULL,          -- e.g. "Speed Limit 60"
    type           TEXT    NOT NULL,          -- e.g. "speed_limit", "stop"
    image_path     TEXT,                      -- asset filename on SPIFFS/etc.
    latitude       REAL    NOT NULL,
    longitude      REAL    NOT NULL,
	  course_min     REAL,
    course_max     REAL,
    message        TEXT,
    alert_distance INTEGER DEFAULT 200,       -- meters before reaching
    created_at     TEXT  ,
    FOREIGN KEY (route_id) REFERENCES routes(id) ON DELETE CASCADE
);

-- 3.5 route_segements
CREATE TABLE IF NOT EXISTS route_segments (
    id            INTEGER PRIMARY KEY AUTOINCREMENT,
    route_id      INTEGER,
    segment_index INTEGER,
    ax            REAL, 
    ay            REAL,
    bx            REAL, 
    by            REAL,
    dx            REAL, 
    dy            REAL
);


-- 4. alerts_history: log when signs were alerted
CREATE TABLE IF NOT EXISTS alerts_history (
    id             INTEGER PRIMARY KEY AUTOINCREMENT,
    signpost_id    INTEGER NOT NULL,
    triggered_at   TEXT    DEFAULT (datetime('now')),
    driver_response TEXT,                     -- 'ack','ignored', etc.
    FOREIGN KEY (signpost_id) REFERENCES signposts(id)
);

-- 5. settings: simple key/value store
CREATE TABLE IF NOT EXISTS settings (
    id        INTEGER PRIMARY KEY AUTOINCREMENT,
    item      TEXT,
    content   TEXT
);

-- Speed up lookups of points & signposts by route
CREATE INDEX IF NOT EXISTS idx_rp_route_seq
    ON route_points(route_id, sequence);

CREATE INDEX IF NOT EXISTS idx_sp_route
    ON signposts(route_id);


-- (all CREATE TABLE / INDEX statements from above)
)";



void initDatabase(sqlite3 *db) {
  char *err = nullptr;
  int rc = sqlite3_exec(db, init_sql, nullptr, nullptr, &err);
  if (rc != SQLITE_OK) {
    Serial.printf("DB Init error: %s\n", err);
    sqlite3_free(err);
  }
}



void SD_Setup() {

  if (!SD.begin(SD_CS_PIN)) {
    Serial.println("Card Mount Failed");
    return;
  }
  uint8_t cardType = SD.cardType();

  if (cardType == CARD_NONE) {
    Serial.println("No SD card attached");
    return;
  }

  Serial.print("SD Card Type: ");
  if (cardType == CARD_MMC) {
    Serial.println("MMC");
  } else if (cardType == CARD_SD) {
    Serial.println("SDSC");
  } else if (cardType == CARD_SDHC) {
    Serial.println("SDHC");
  } else {
    Serial.println("UNKNOWN");
  }

  uint64_t cardSize = SD.cardSize() / (1024 * 1024);
  Serial.printf("SD Card Size: %lluMB\n", cardSize);

  listDir(SD, "/", 0);
  // listDir(SD, "/", 0);
  // removeDir(SD, "/mydir");
  // listDir(SD, "/", 2);
  // writeFile(SD, "/hello.txt", "Hello ");
  // appendFile(SD, "/hello.txt", "World!\n");
  // readFile(SD, "/hello.txt");
  // deleteFile(SD, "/foo.txt");
  // renameFile(SD, "/hello.txt", "/foo.txt");
  // readFile(SD, "/foo.txt");
  // testFileIO(SD, "/test.txt");
  Serial.printf("Total space: %lluMB\n", SD.totalBytes() / (1024 * 1024));
  Serial.printf("Used space: %lluMB\n", SD.usedBytes() / (1024 * 1024));
}

void listDir(fs::FS &fs, const char *dirname, uint8_t levels) {
  Serial.printf("Listing directory: %s\n", dirname);

  File root = fs.open(dirname);
  if (!root) {
    Serial.println("Failed to open directory");
    return;
  }
  if (!root.isDirectory()) {
    Serial.println("Not a directory");
    return;
  }

  File file = root.openNextFile();
  while (file) {
    if (file.isDirectory()) {
      Serial.print("  DIR : ");
      Serial.println(file.name());
      if (levels) {
        listDir(fs, file.path(), levels - 1);
      }
    } else {
      Serial.print("  FILE: ");
      Serial.print(file.name());
      Serial.print("  SIZE: ");
      Serial.println(file.size());
    }
    file = root.openNextFile();
  }
}

void createDir(fs::FS &fs, const char *path) {
  Serial.printf("Creating Dir: %s\n", path);
  if (fs.mkdir(path)) {
    Serial.println("Dir created");
  } else {
    Serial.println("mkdir failed");
  }
}

void removeDir(fs::FS &fs, const char *path) {
  Serial.printf("Removing Dir: %s\n", path);
  if (fs.rmdir(path)) {
    Serial.println("Dir removed");
  } else {
    Serial.println("rmdir failed");
  }
}

void readFile(fs::FS &fs, const char *path) {
  Serial.printf("Reading file: %s\n", path);

  File file = fs.open(path);
  if (!file) {
    Serial.println("Failed to open file for reading");
    return;
  }

  Serial.print("Read from file: ");
  while (file.available()) {
    Serial.write(file.read());
  }
  file.close();
}

void writeFile(fs::FS &fs, const char *path, const char *message) {
  Serial.printf("Writing file: %s\n", path);

  File file = fs.open(path, FILE_WRITE);
  if (!file) {
    Serial.println("Failed to open file for writing");
    return;
  }
  if (file.print(message)) {
    Serial.println("File written");
  } else {
    Serial.println("Write failed");
  }
  file.close();
}

void appendFile(fs::FS &fs, const char *path, const char *message) {
  Serial.printf("Appending to file: %s\n", path);

  File file = fs.open(path, FILE_APPEND);
  if (!file) {
    Serial.println("Failed to open file for appending");
    return;
  }
  if (file.print(message)) {
    Serial.println("Message appended");
  } else {
    Serial.println("Append failed");
  }
  file.close();
}

void renameFile(fs::FS &fs, const char *path1, const char *path2) {
  Serial.printf("Renaming file %s to %s\n", path1, path2);
  if (fs.rename(path1, path2)) {
    Serial.println("File renamed");
  } else {
    Serial.println("Rename failed");
  }
}

void deleteFile(fs::FS &fs, const char *path) {
  Serial.printf("Deleting file: %s\n", path);
  if (fs.remove(path)) {
    Serial.println("File deleted");
  } else {
    Serial.println("Delete failed");
  }
}

void testFileIO(fs::FS &fs, const char *path) {
  File file = fs.open(path);
  static uint8_t buf[512];
  size_t len = 0;
  uint32_t start = millis();
  uint32_t end = start;
  if (file) {
    len = file.size();
    size_t flen = len;
    start = millis();
    while (len) {
      size_t toRead = len;
      if (toRead > 512) {
        toRead = 512;
      }
      file.read(buf, toRead);
      len -= toRead;
    }
    end = millis() - start;
    Serial.printf("%u bytes read for %lu ms\n", flen, end);
    file.close();
  } else {
    Serial.println("Failed to open file for reading");
  }

  file = fs.open(path, FILE_WRITE);
  if (!file) {
    Serial.println("Failed to open file for writing");
    return;
  }

  size_t i;
  start = millis();
  for (i = 0; i < 2048; i++) {
    file.write(buf, 512);
  }
  end = millis() - start;
  Serial.printf("%u bytes written for %lu ms\n", 2048 * 512, end);
  file.close();
}

const char *data = "Callback function called";
static int callback(void *data, int argc, char **argv, char **azColName) {
  int i;
  Serial.printf("%s: ", (const char *)data);
  for (i = 0; i < argc; i++) {
    Serial.printf("%s = %s\n", azColName[i], argv[i] ? argv[i] : "NULL");
  }
  Serial.printf("\n");
  return 0;
}

int openDb(const char *filename, sqlite3 **db) {
  int rc = sqlite3_open(filename, db);
  if (rc) {
    Serial.printf("Can't open database: %s\n", sqlite3_errmsg(*db));
    return rc;
  } else {
    Serial.printf("Opened database successfully\n");
  }
  return rc;
}

char *zErrMsg = 0;
int db_exec(sqlite3 *db, const char *sql) {
  Serial.println(sql);
  long start = micros();
  int rc = sqlite3_exec(db, sql, callback, (void *)data, &zErrMsg);
  if (rc != SQLITE_OK) {
    Serial.printf("SQL error: %s\n", zErrMsg);
    sqlite3_free(zErrMsg);
  } else {
    Serial.printf("Operation done successfully\n");
  }
  Serial.print(F("Time taken:"));
  Serial.println(micros() - start);
  return rc;
}


sqlite3 *db;



void setup() {
  Serial.begin(115200);
  Serial.println("Booting...");
  delay(3000);
  // initiating a file system
  Serial.println("Starting the file manager ");
  SD_Setup();
  //initialize sql database
  sqlite3_initialize();
  if (openDb("/sd/database/roadsign.db", &db))
    return;
  int rc = db_exec(db, init_sql);
  if (rc != SQLITE_OK) {
    Serial.println("failed to Start the db in the file ");
    
  } else {
    Serial.println("Started the db successfully!");
    
  }
  sqlite3_close(db);


}

void loop() {
}