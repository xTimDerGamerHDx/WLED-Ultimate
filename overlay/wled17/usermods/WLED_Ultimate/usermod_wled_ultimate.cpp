#include "wled.h"

static const char ULTIMATE_NAME[] PROGMEM = "WLED Ultimate";

static bool ultimate17AudioEngineMaster = true;
static bool ultimate17ParticleFxMaster = true;
static bool ultimate17AudioParticleFxMaster = true;

static bool ultimate17GetAudio(float &volume, uint8_t *&fft, bool &peak) {
  um_data_t *data = nullptr;
  if (!usermods.getUMData(&data, USERMOD_ID_AUDIOREACTIVE) || data == nullptr || data->u_size < 4) return false;
  if (data->u_data[0] == nullptr || data->u_data[2] == nullptr || data->u_data[3] == nullptr) return false;
  volume = *reinterpret_cast<float*>(data->u_data[0]);
  fft = reinterpret_cast<uint8_t*>(data->u_data[2]);
  peak = *reinterpret_cast<bool*>(data->u_data[3]);
  return true;
}

static void mode_ultimate17_audio_particles() {
  if (!ultimate17AudioEngineMaster || !ultimate17ParticleFxMaster || !ultimate17AudioParticleFxMaster) {
    SEGMENT.fadeToBlackBy(96);
    return;
  }

  float volume = 0.0f;
  uint8_t *fft = nullptr;
  bool peak = false;
  if (!ultimate17GetAudio(volume, fft, peak) || SEGLEN == 0) {
    SEGMENT.fadeToBlackBy(96);
    return;
  }

  const uint8_t bass = max(fft[0], fft[1]);
  const uint8_t mids = max(fft[5], fft[7]);
  const uint8_t treble = max(fft[12], fft[15]);
  SEGMENT.fadeToBlackBy(12 + ((255 - SEGMENT.intensity) >> 2));

  uint8_t count = 1 + (bass >> 5) + (mids >> 6);
  if (peak) count += 5;
  if (count > 12) count = 12;

  for (uint8_t i = 0; i < count; i++) {
    uint32_t phase = (millis() * (2U + (SEGMENT.speed >> 6))) + (i * 977U) + (bass * 17U) + (treble * 7U);
    uint16_t pos = phase % SEGLEN;
    uint8_t pal = uint8_t(bass + (i * 23U) + (treble >> 1));
    uint8_t level = max(bass, max(mids, treble));
    uint8_t bri = qadd8(72, level);
    if (volume > 255.0f) bri = 255;
    uint32_t color = SEGMENT.color_from_palette(pal, false, true, 0, bri);
    SEGMENT.addPixelColor(pos, color, true);
    if (peak && SEGLEN > 2) {
      SEGMENT.addPixelColor((pos + 1) % SEGLEN, color, true);
      SEGMENT.addPixelColor((pos + SEGLEN - 1) % SEGLEN, color, true);
    }
  }
}

static const char _data_ULTIMATE17_AUDIO_PARTICLES[] PROGMEM =
  "Ultimate Audio Particles@Motion,Trail;!,!;!;1;pal=11";

static void mode_ultimate17_audio_spectrum() {
  if (!ultimate17AudioEngineMaster || !ultimate17ParticleFxMaster || !ultimate17AudioParticleFxMaster) {
    SEGMENT.fadeToBlackBy(96);
    return;
  }

  float volume = 0.0f;
  uint8_t *fft = nullptr;
  bool peak = false;
  if (!ultimate17GetAudio(volume, fft, peak) || SEGLEN == 0) {
    SEGMENT.fadeToBlackBy(96);
    return;
  }

  SEGMENT.fadeToBlackBy(80);
  uint8_t threshold = 8 + ((255 - SEGMENT.intensity) >> 3);
  for (uint16_t i = 0; i < SEGLEN; i++) {
    uint8_t bin = (uint32_t(i) * 16U) / SEGLEN;
    if (bin > 15) bin = 15;
    uint8_t level = fft[bin];
    if (level > threshold) {
      uint8_t bri = qadd8(48, level);
      uint32_t color = SEGMENT.color_from_palette(bin * 16U, false, true, 0, bri);
      SEGMENT.setPixelColor(i, color);
    }
  }
  if (peak) {
    uint16_t center = SEGLEN >> 1;
    SEGMENT.setPixelColor(center, SEGMENT.color_from_palette(255, false, true, 0, 255));
  }
}

static const char _data_ULTIMATE17_AUDIO_SPECTRUM[] PROGMEM =
  "Ultimate Audio Spectrum@Speed,Sensitivity;!,!;!;1;pal=71";



class WLEDUltimate17Usermod : public Usermod {
  private:
    bool advancedAudioEngine = true;
    bool particleFx = true;
    bool audioParticleFx = true;
    bool wledMmEffects = false;
    bool ethernet = true;
    bool wifiFallback = true;
    bool audioUdpSync = true;
    bool highPerformanceMode = true;
    bool psramLedBuffer = false;
    bool experimentalEffects = true;
    bool initDone = false;
    uint8_t highPerformanceFps = 60;

    bool psramAvailable() const {
#if defined(BOARD_HAS_PSRAM) || defined(WLED_USE_PSRAM) || defined(WLED_USE_PSRAM_JSON) || defined(WLED_ULTIMATE_PSRAM)
      return true;
#else
      return false;
#endif
    }

    bool ethernetAvailable() const {
#if defined(WLED_USE_ETHERNET) || defined(WLED_ULTIMATE_ETHERNET)
      return true;
#else
      return false;
#endif
    }

    void applyRuntime() {
      ultimate17AudioEngineMaster = advancedAudioEngine;
      ultimate17ParticleFxMaster = particleFx;
      ultimate17AudioParticleFxMaster = audioParticleFx;
      if (!psramAvailable()) psramLedBuffer = false;
      if (!ethernetAvailable()) ethernet = false;
      uint8_t fps = highPerformanceFps;
      if (fps < 20) fps = 20;
      if (fps > 120) fps = 120;
      highPerformanceFps = fps;
      strip.setTargetFps(highPerformanceMode ? fps : 42);
    }

  public:
    void setup() override {
      applyRuntime();
      strip.addEffect(255, &mode_ultimate17_audio_particles, _data_ULTIMATE17_AUDIO_PARTICLES);
      strip.addEffect(255, &mode_ultimate17_audio_spectrum, _data_ULTIMATE17_AUDIO_SPECTRUM);
      server.on("/ultimate", HTTP_GET, [](AsyncWebServerRequest *request) {
        request->send_P(200, "text/html", WLED_ULTIMATE_V2_PAGE);
      });
      initDone = true;
    }

    void addToJsonInfo(JsonObject& root) override {
      JsonObject user = root["u"];
      if (user.isNull()) user = root.createNestedObject("u");
      JsonArray v = user.createNestedArray("WLED Ultimate");
      v.add(F("17dev Control Layer v3"));
      JsonArray p = user.createNestedArray("Ultimate Dashboard");
      p.add(F("/ultimate"));
    }

    void addToJsonState(JsonObject& root) override {
      JsonObject u = root["ultimate"];
      if (u.isNull()) u = root.createNestedObject("ultimate");
      u["advancedAudioEngine"] = advancedAudioEngine;
      u["particleFx"] = particleFx;
      u["audioParticleFx"] = audioParticleFx;
      u["wledMmEffects"] = wledMmEffects;
      u["ethernet"] = ethernet;
      u["wifiFallback"] = wifiFallback;
      u["audioUdpSync"] = audioUdpSync;
      u["highPerformanceMode"] = highPerformanceMode;
      u["highPerformanceFps"] = highPerformanceFps;
      u["psramLedBuffer"] = psramLedBuffer;
      u["experimentalEffects"] = experimentalEffects;
      JsonObject c = u.createNestedObject("capabilities");
      c["audioAvailable"] = true;
#if defined(WLED_DISABLE_PARTICLESYSTEM1D) && defined(WLED_DISABLE_PARTICLESYSTEM2D)
      c["particleAvailable"] = false;
#else
      c["particleAvailable"] = true;
#endif
      c["audioParticleAvailable"] = true;
      c["mmEffectsAvailable"] = false;
      c["ethernetAvailable"] = ethernetAvailable();
      c["wifiAvailable"] = true;
      c["performanceAvailable"] = true;
      c["psramAvailable"] = psramAvailable();
      c["experimentalAvailable"] = true;
    }

    void readFromJsonState(JsonObject& root) override {
      if (!initDone) return;
      JsonObject u = root["ultimate"];
      if (u.isNull()) return;
      bool before[10] = {advancedAudioEngine,particleFx,audioParticleFx,wledMmEffects,ethernet,wifiFallback,audioUdpSync,highPerformanceMode,psramLedBuffer,experimentalEffects};
      uint8_t oldFps = highPerformanceFps;
      advancedAudioEngine = u["advancedAudioEngine"] | advancedAudioEngine;
      particleFx = u["particleFx"] | particleFx;
      audioParticleFx = u["audioParticleFx"] | audioParticleFx;
      wledMmEffects = u["wledMmEffects"] | wledMmEffects;
      ethernet = u["ethernet"] | ethernet;
      wifiFallback = u["wifiFallback"] | wifiFallback;
      audioUdpSync = u["audioUdpSync"] | audioUdpSync;
      highPerformanceMode = u["highPerformanceMode"] | highPerformanceMode;
      highPerformanceFps = u["highPerformanceFps"] | highPerformanceFps;
      psramLedBuffer = u["psramLedBuffer"] | psramLedBuffer;
      experimentalEffects = u["experimentalEffects"] | experimentalEffects;
      applyRuntime();
      bool after[10] = {advancedAudioEngine,particleFx,audioParticleFx,wledMmEffects,ethernet,wifiFallback,audioUdpSync,highPerformanceMode,psramLedBuffer,experimentalEffects};
      bool changed = oldFps != highPerformanceFps;
      for (uint8_t i=0;i<10;i++) changed |= before[i] != after[i];
      if (changed) doSerializeConfig = true;
    }

    void addToConfig(JsonObject& root) override {
      JsonObject top = root.createNestedObject(FPSTR(ULTIMATE_NAME));
      top["Advanced Audio Engine"] = advancedAudioEngine;
      top["Particle FX"] = particleFx;
      top["Audio Particle FX"] = audioParticleFx;
      top["WLED-MM Effects"] = wledMmEffects;
      top["Ethernet"] = ethernet;
      top["WiFi fallback"] = wifiFallback;
      top["Audio UDP Sync"] = audioUdpSync;
      top["High Performance Mode"] = highPerformanceMode;
      top["High Performance FPS"] = highPerformanceFps;
      top["PSRAM LED Buffer"] = psramLedBuffer;
      top["Experimental Effects"] = experimentalEffects;
    }

    bool readFromConfig(JsonObject& root) override {
      JsonObject top = root[FPSTR(ULTIMATE_NAME)];
      bool complete = !top.isNull();
      complete &= getJsonValue(top["Advanced Audio Engine"], advancedAudioEngine, true);
      complete &= getJsonValue(top["Particle FX"], particleFx, true);
      complete &= getJsonValue(top["Audio Particle FX"], audioParticleFx, true);
      complete &= getJsonValue(top["WLED-MM Effects"], wledMmEffects, false);
      complete &= getJsonValue(top["Ethernet"], ethernet, true);
      complete &= getJsonValue(top["WiFi fallback"], wifiFallback, true);
      complete &= getJsonValue(top["Audio UDP Sync"], audioUdpSync, true);
      complete &= getJsonValue(top["High Performance Mode"], highPerformanceMode, true);
      complete &= getJsonValue(top["High Performance FPS"], highPerformanceFps, 60);
      complete &= getJsonValue(top["PSRAM LED Buffer"], psramLedBuffer, false);
      complete &= getJsonValue(top["Experimental Effects"], experimentalEffects, true);
      if (initDone) applyRuntime();
      return complete;
    }
};

static WLEDUltimate17Usermod wledUltimate17;
REGISTER_USERMOD(wledUltimate17);
