void advertiseApple() {
  // 1. Случайный MAC
  uint8_t addr[6];
  esp_fill_random(addr, 6);
  addr[5] |= 0xC0;
  NimBLEAddress bleAddr(addr, BLE_ADDR_TYPE_RANDOM);
  NimBLEDevice::setOwnAddr(bleAddr);
  NimBLEDevice::setOwnAddrType(BLE_OWN_ADDR_RANDOM);

  // 2. Собрать пакет Apple
  NimBLEAdvertisementData data;
  const uint8_t* model = APPLE_MODELS[random(sizeof(APPLE_MODELS) / 2)];
  uint8_t p[31];
  int i = 0;
  p[i++] = 0x1e;
  p[i++] = 0xff;
  p[i++] = 0x4c; p[i++] = 0x00;
  p[i++] = 0x07;
  p[i++] = 0x19;
  p[i++] = 0x07;
  p[i++] = model[0]; p[i++] = model[1];
  p[i++] = 0x55;
  while (i < 31) p[i++] = random(256);
  data.addData((char*)p, 31);   // ← ИСПРАВЛЕНО под NimBLE 1.4.3

  // 3. Отправить
  NimBLEAdvertising* pAdv = NimBLEDevice::getAdvertising();
  pAdv->stop();
  pAdv->setAdvertisementData(data);
  pAdv->start();
}
