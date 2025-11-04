#include "esp_now.h"
#include "esp_wifi.h"
#include <esp_mac.h>  // For the MAC2STR and MACSTR macros



#define MAX_CHUNK_SIZE 200
#define MAX_IMAGE_SIZE  MAX_IMG_SIZE 

//////////////////////////////////////////structures///////////////////////////////////////////

enum MessageType : uint8_t {
  NEW_MESSAGE = 0,
  SIGN_LIST = 1,
  POSITION = 2,
  CURRENT_SIGN = 3,
  SLAVE_COMMAND = 4,
  IMAGE_CHUNK = 5,
  IMAGE_START = 6,
  IMAGE_END = 7,
  ACK_PACKET = 8,
};

// Used in all packets

bool ackReceived = false;
uint16_t expectedAckForId;
uint16_t expectedAckForChunk;

unsigned long ackTimeoutMs = 50;
unsigned long ackStartTime;



struct PacketHeader {
  MessageType type;
  uint16_t image_id;      // Unique per image
  uint16_t chunk_index;   // Index of the chunk
  uint16_t total_chunks;  // Sent only in IMAGE_START
};


struct NewMessage {
  PacketHeader header;
  char message[100];
};

struct SignList {
  PacketHeader header;
  uint8_t sign_count;
  char sign_names[10][20];  // max 10 signs
};

struct PositionData {
  PacketHeader header;
  double latitude;
  double longitude;
  char datetime[25];
};


struct ImageChunk {
  PacketHeader header;
  uint8_t data[MAX_CHUNK_SIZE];
};


struct AckPacket {
  PacketHeader header;
  uint16_t ack_for_id;       // ID of the original message/image
  uint16_t ack_for_chunk;    // Optional: chunk index if needed
};


struct Sign {
  char name[20];
  uint8_t image[150 * 150 * 2]; // raw RGB565 or similar
};

struct CurrentSign {
  PacketHeader header;
  double latitude;
  double longitude;
  Sign sign;
};

struct SlaveCommand {
  PacketHeader header;
  uint8_t command_id; // define meanings on both ends
};


class ESPNOWServer {
public:
  void begin() {
    WiFi.mode(WIFI_AP);
    esp_now_init();
    esp_now_register_recv_cb(OnDataRecv);
  }

  void addPeer(uint8_t *mac) {
    esp_now_peer_info_t peerInfo = {};
    memcpy(peerInfo.peer_addr, mac, 6);
    peerInfo.channel = 0;
    peerInfo.encrypt = false;
    esp_now_add_peer(&peerInfo);
  }

  void sendPacket(uint8_t *mac, const uint8_t *data, size_t len) {
    esp_now_send(mac, data, len);
  }


  void sendImage(uint8_t *peer_mac, uint8_t *image_data, size_t image_size, uint16_t image_id) {
    const size_t chunk_count = (image_size + MAX_CHUNK_SIZE - 1) / MAX_CHUNK_SIZE;

    // Optional: Notify receiver image transmission is starting
    PacketHeader start = { IMAGE_START, image_id, 0, (uint16_t)chunk_count };
    esp_now_send(peer_mac, (uint8_t *)&start, sizeof(start));

    delay(10); // allow receiver to prepare

    // Send each chunk
    for (uint16_t i = 0; i < chunk_count; ++i) {
      ImageChunk chunk;
      chunk.header = { IMAGE_CHUNK, image_id, i, (uint16_t)chunk_count };

      size_t offset = i * MAX_CHUNK_SIZE;
      size_t len = min(MAX_CHUNK_SIZE, image_size - offset);
      memcpy(chunk.data, image_data + offset, len);

      sendChunkWithAck(peer_mac,(uint8_t *)&chunk , sizeof(PacketHeader) + len);
      // esp_now_send(peer_mac, , );
      delay(3); // pacing delay
    }

    // Optional: Notify receiver image transmission is done
    PacketHeader end = { IMAGE_END, image_id, 0, 0 };
    esp_now_send(peer_mac, (uint8_t *)&end, sizeof(end));
  }

  static void OnDataRecv(const uint8_t *mac, const uint8_t *data, int len) {
    PacketHeader *header = (PacketHeader *)data;
    if (header->type == SLAVE_COMMAND) {
      SlaveCommand *cmd = (SlaveCommand *)data;
      Serial.printf("Slave Command Received: %d\n", cmd->command_id);
      // Handle command
    }
  }

private:
  void sendChunkWithAck(uint8_t *mac, ImageChunk *chunk, size_t len) {
    ackReceived = false;
    expectedAckForId = chunk->header.image_id;
    expectedAckForChunk = chunk->header.chunk_index;

    esp_now_send(mac, (uint8_t *)chunk, len);
    ackStartTime = millis();

    while (!ackReceived && millis() - ackStartTime < ackTimeoutMs) {
      delay(1); // wait for ack
    }

    if (!ackReceived) {
      Serial.println("ACK not received, retrying...");
      sendChunkWithAck(mac, chunk, len); // retry (or use a retry limit)
    }
  }

};


class ESPNOWClient {
public:
  void begin() {
    WiFi.mode(WIFI_STA);
    esp_now_init();
    esp_now_register_recv_cb(OnDataRecv);
  }

  void addPeer(uint8_t *mac) {
    esp_now_peer_info_t peerInfo = {};
    memcpy(peerInfo.peer_addr, mac, 6);
    peerInfo.channel = 0;
    peerInfo.encrypt = false;
    esp_now_add_peer(&peerInfo);
  }

  void sendCommand(uint8_t *mac, uint8_t cmdId) {
    SlaveCommand cmd = { {SLAVE_COMMAND, 1}, cmdId };
    esp_now_send(mac, (uint8_t *)&cmd, sizeof(cmd));
  }

  static void OnDataRecv(const uint8_t *mac, const uint8_t *data, int len) {
    const PacketHeader *header = (PacketHeader *)data;

    switch (header->type) {
      case NEW_MESSAGE: {
        NewMessage *msg = (NewMessage *)data;
        Serial.printf("Message: %s\n", msg->message);
        break;
      }
      case SIGN_LIST: {
        SignList *list = (SignList *)data;
        for (int i = 0; i < list->sign_count; ++i)
          Serial.printf("Sign %d: %s\n", i, list->sign_names[i]);
        break;
      }
      case POSITION: {
        PositionData *pos = (PositionData *)data;
        Serial.printf("Pos: %f,%f\nTime: %s\n", pos->latitude, pos->longitude, pos->datetime);
        break;
      }
      case CURRENT_SIGN: {
        CurrentSign *sign = (CurrentSign *)data;
        Serial.printf("Current Sign: %s at %f,%f\n", sign->sign.name, sign->latitude, sign->longitude);
        // Render image on display
        break;
      }
      case IMAGE_START:
        current_image_id = hdr->image_id;
        expected_chunks = hdr->total_chunks;
        received_chunks = 0;
        receiving = true;
        memset(current_image, 0, MAX_IMAGE_SIZE);
        break;

      case IMAGE_CHUNK: {
        if (!receiving || hdr->image_id != current_image_id) break;

        const ImageChunk *chunk = (const ImageChunk *)data;
        size_t offset = chunk->header.chunk_index * MAX_CHUNK_SIZE;
        size_t payload_len = len - sizeof(PacketHeader);

        if (offset + payload_len <= MAX_IMAGE_SIZE) {
          memcpy(current_image + offset, chunk->data, payload_len);
          received_chunks++;
        }

        // Send ACK back
        AckPacket ack = { {ACK_PACKET, chunk->header.image_id, 0}, chunk->header.image_id, chunk->header.chunk_index };
        esp_now_send(mac, (uint8_t *)&ack, sizeof(ack));
        break;
        }
        case IMAGE_END:
          if (hdr->image_id == current_image_id && received_chunks == expected_chunks) {
            Serial.println("Image fully received.");
            // Send ACK back
            AckPacket ack = { {ACK_PACKET, chunk->header.image_id, 0}, chunk->header.image_id, chunk->header.chunk_index };
            esp_now_send(mac, (uint8_t *)&ack, sizeof(ack));

            // Now current_image[] contains the full raw image
            // You can render to screen here
          }
          receiving = false;
          break;
    }
  }
};



