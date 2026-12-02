void advertiseApple() {
  // 1. Случайный MAC
  uint8_t addr[6];
  esp_fill_random(addr, 6);
  addr[5] |= 0xC0; // static random address
  NimBLEDevice::setOwnAddr(addr);
  NimBLEDevice::setOwnAddrType(BLE_OWN_ADDR_RANDOM);

  // 2. Собрать пакет Apple
  NimBLEAdvertisementData data;
  const uint8_t* model = APPLE_MODELS[random(sizeof(APPLE_MODELS) / 2)];
  uint8_t p[31];
  int i = 0;
  p[i++] = 0x1e;            // длина
  p[i++] = 0xff;            // manufacturer specific
  p[i++] = 0x4c; p[i++] = 0x00; // Apple
  p[i++] = 0x07;            // proximity pairing
  p[i++] = 0x19;            // payload length
  p[i++] = 0x07;
  p[i++] = model[0]; p[i++] = model[1];
  p[i++] = 0x55;            // status
  while (i < 31) p[i++] = random(256);
  data.addData((const uint8_t*)p, 31);   // ← ИЗМЕНЁННАЯ СТРОКА

  // 3. Отправить
  pAdv->stop();
  pAdv->setAdvertisementData(data);
  pAdv->start();
}
