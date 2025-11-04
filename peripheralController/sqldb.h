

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
    id INTEGER PRIMARY KEY,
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

-- 3. signposts: road‐sign locations tied to a route
CREATE TABLE IF NOT EXISTS signposts (
    id             INTEGER PRIMARY KEY AUTO_INCREMENT,
    route_id       INTEGER NOT NULL,
    name           TEXT    NOT NULL,          -- e.g. "Speed Limit 60"
    type           TEXT    NOT NULL,          -- e.g. "speed_limit", "stop"
    image_path     TEXT,                      -- asset filename on SPIFFS/etc.
    latitude       REAL    NOT NULL,
    longitude      REAL    NOT NULL,
	course_min REAL,
    course_max REAL,
    message TEXT,
    alert_distance INTEGER DEFAULT 200,       -- meters before reaching
    created_at     TEXT  ,
    FOREIGN KEY (route_id) REFERENCES routes(id) ON DELETE CASCADE
);

-- 3.5 route_segements
CREATE TABLE IF NOT EXISTS route_segments (
    id INTEGER PRIMARY KEY,
    route_id INTEGER,
    segment_index INTEGER,
    ax REAL, 
    ay REAL,
    bx REAL, 
    by REAL,
    dx REAL, 
    dy REAL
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
    id    INTEGER PRIMARY KEY,
    item   TEXT,
    content TEXT
);

-- Speed up lookups of points & signposts by route
CREATE INDEX IF NOT EXISTS idx_rp_route_seq
    ON route_points(route_id, sequence);

CREATE INDEX IF NOT EXISTS idx_sp_route
    ON signposts(route_id);


-- (all CREATE TABLE / INDEX statements from above)
)";



const char * databaseloc = "/sd/database/roadsign.db";

void initDatabase() {
  char* err = nullptr;
  //getting the db object from sd card
  int rcc = sqlite3_open(databaseloc, &roadSignDb);
  if (rcc) {
    printf("counldnt open the database %s \n\r", databaseloc);
      //creating the database the db content
    int rc = sqlite3_exec(roadSignDb, init_sql, nullptr, nullptr, &err);
    if (rc != SQLITE_OK) {
      Serial.printf("DB Init error: %s\n", err);
      sqlite3_free(err);
    }
  } else {
    printf(" database %s  opened successfully\n\r", databaseloc);
  }


}
