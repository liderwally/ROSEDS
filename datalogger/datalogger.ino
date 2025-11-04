#include <WiFi.h>
#include <WebServer.h>
#include <SPI.h>
#include <SD.h>
#include <sqlite3.h>

#define SD_CS 5

const char* ssid = "RoadSignUploader";
const char* password = "upload123";

WebServer server(80);
sqlite3 *db = NULL;
char db_path[100] = "/sd/database/roadsign.db";

void handleRoot() {
  String html = "<html><head><title>Road System Uploader</title></head><body>";

  html += "<h2>Upload Road Sign Image</h2><form method='POST' action='/upload' enctype='multipart/form-data'>";
  html += "<input type='file' name='upload'><input type='submit' value='Upload'></form>";

  html += "<h2>Select Database (roadsystem.db)</h2><form method='POST' action='/select_db'>";
  html += "<input type='text' name='db_file' value='/sd/roadsystem.db'><input type='submit' value='Select DB'></form>";

  html += "<h2>Create Route</h2><form method='POST' action='/create_route'>";
  html += "Name: <input name='name'><br>";
  html += "Rectangle Area (lat1, lon1, lat2, lon2):<br>";
  html += "<input name='lat1'> <input name='lon1'> <input name='lat2'> <input name='lon2'><br>";
  html += "<input type='submit' value='Add Route'></form>";

  html += "<h2>Create Route Segment</h2><form method='POST' action='/create_segment'>";
  html += "Route ID: <input name='route_id'><br>";
  html += "Segment Name: <input name='segment_name'><br>";
  html += "<input type='submit' value='Add Segment'></form>";

  html += "<h2>View All Routes</h2><a href='/view_routes'>Show Routes</a><br>";
  html += "<h2>View All Segments</h2><a href='/view_segments'>Show Segments</a><br>";

  html += "</body></html>";
  server.send(200, "text/html", html);
}

void handleUpload() {
  HTTPUpload& upload = server.upload();
  if (upload.status == UPLOAD_FILE_START) {
    String filename = "/sd/roadsigns/" + upload.filename;
    File file = SD.open(filename.c_str(), FILE_WRITE);
    file.close();
  } else if (upload.status == UPLOAD_FILE_WRITE) {
    String filename = "/sd/roadsigns/" + upload.filename;
    File file = SD.open(filename.c_str(), FILE_APPEND);
    if (file) file.write(upload.buf, upload.currentSize);
    file.close();
  }
  if (upload.status == UPLOAD_FILE_END) {
    server.send(200, "text/plain", "Upload successful");
  }
}

void handleSelectDB() {
  String file = server.arg("db_file");
  strncpy(db_path, file.c_str(), sizeof(db_path));
  server.send(200, "text/plain", "Database selected: " + file);
}

void handleCreateRoute() {
  String name = server.arg("name");
  String lat1 = server.arg("lat1");
  String lon1 = server.arg("lon1");
  String lat2 = server.arg("lat2");
  String lon2 = server.arg("lon2");

  sqlite3_close(db);
  sqlite3_open(db_path, &db);

  String sql = "INSERT INTO routes (name, lat1, lon1, lat2, lon2) VALUES ('" +
               name + "', " + lat1 + ", " + lon1 + ", " + lat2 + ", " + lon2 + ");";
  char* errMsg;
  int rc = sqlite3_exec(db, sql.c_str(), NULL, NULL, &errMsg);

  if (rc != SQLITE_OK) {
    server.send(500, "text/plain", String("DB Error: ") + errMsg);
    sqlite3_free(errMsg);
  } else {
    server.send(200, "text/plain", "Route added");
  }
  sqlite3_close(db);
}

void handleCreateSegment() {
  String route_id = server.arg("route_id");
  String name = server.arg("segment_name");

  sqlite3_close(db);
  sqlite3_open(db_path, &db);

  String sql = "INSERT INTO segments (route_id, name) VALUES (" + route_id + ", '" + name + "');";
  char* errMsg;
  int rc = sqlite3_exec(db, sql.c_str(), NULL, NULL, &errMsg);

  if (rc != SQLITE_OK) {
    server.send(500, "text/plain", String("DB Error: ") + errMsg);
    sqlite3_free(errMsg);
  } else {
    server.send(200, "text/plain", "Segment added");
  }
  sqlite3_close(db);
}

void handleViewRoutes() {
  sqlite3_close(db);
  sqlite3_open(db_path, &db);

  String html = "<html><body><h2>All Routes</h2><ul>";
  const char* sql = "SELECT id, name, lat1, lon1, lat2, lon2 FROM routes;";
  sqlite3_stmt* stmt;
  if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) == SQLITE_OK) {
    while (sqlite3_step(stmt) == SQLITE_ROW) {
      html += "<li>ID: " + String(sqlite3_column_int(stmt, 0)) + ", Name: " + (const char*)sqlite3_column_text(stmt, 1) +
              ", Area: (" + String(sqlite3_column_double(stmt, 2)) + ", " + String(sqlite3_column_double(stmt, 3)) +
              ") to (" + String(sqlite3_column_double(stmt, 4)) + ", " + String(sqlite3_column_double(stmt, 5)) + ")</li>";
    }
    sqlite3_finalize(stmt);
  }
  html += "</ul></body></html>";
  server.send(200, "text/html", html);
  sqlite3_close(db);
}

void handleViewSegments() {
  sqlite3_close(db);
  sqlite3_open(db_path, &db);

  String html = "<html><body><h2>All Segments</h2><ul>";
  const char* sql = "SELECT id, route_id, name FROM segments;";
  sqlite3_stmt* stmt;
  if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) == SQLITE_OK) {
    while (sqlite3_step(stmt) == SQLITE_ROW) {
      html += "<li>ID: " + String(sqlite3_column_int(stmt, 0)) + ", Route ID: " +
              String(sqlite3_column_int(stmt, 1)) + ", Name: " + (const char*)sqlite3_column_text(stmt, 2) + "</li>";
    }
    sqlite3_finalize(stmt);
  }
  html += "</ul></body></html>";
  server.send(200, "text/html", html);
  sqlite3_close(db);
}

void setup() {
  Serial.begin(115200);
  WiFi.softAP(ssid, password);
  Serial.print("AP IP: ");
  Serial.println(WiFi.softAPIP());

  if (!SD.begin(SD_CS)) {
    Serial.println("SD init failed!");
    return;
  }

  server.on("/", handleRoot);
  server.on("/upload", HTTP_POST, []() { server.send(200); }, handleUpload);
  server.on("/select_db", HTTP_POST, handleSelectDB);
  server.on("/create_route", HTTP_POST, handleCreateRoute);
  server.on("/create_segment", HTTP_POST, handleCreateSegment);
  server.on("/view_routes", HTTP_GET, handleViewRoutes);
  server.on("/view_segments", HTTP_GET, handleViewSegments);

  server.begin();
  Serial.println("Server started");
}

void loop() {
  server.handleClient();
}
