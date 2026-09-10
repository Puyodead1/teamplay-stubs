// SPDX-License-Identifier: GPL-3.0-only
// Copyright (c) 2026 Puyodead1

#include "dbio.h"
#include <fstream>
#include <map>
#include <nlohmann/json.hpp>
#include <string.h>
#include <string>
#include <vector>

static std::map<std::string, long long> adjustValues;
static nlohmann::json settings;

static void LoadSettings() {
  std::ifstream f("db_settings.json");
  if (f.is_open()) {
    try {
      settings = nlohmann::json::parse(f);
    } catch (...) {
      settings = {};
    }
  }
}

static void SaveSettings() {
  std::ofstream f("db_settings.json");
  if (f.is_open())
    f << settings.dump(4);
}

struct Asset {
  long long kind;
  long long loc;
  long long type;
  long long category;
  std::string path;
  std::string preview;
  long long id;
};

static std::vector<Asset> assets;
static long long nextAssetId = 1;

// helper to filter assets
static std::vector<Asset *> QueryAssets(long long kind, long long loc,
                                        long long type, long long category) {
  std::vector<Asset *> result;
  for (auto &a : assets) {
    if (a.kind == kind && a.loc == loc && a.type == type &&
        a.category == category)
      result.push_back(&a);
  }
  return result;
}

extern "C" {

DBIO_API int DBInit(const char *dbPath) { return 1; }

DBIO_API int DBShutdown() { return 1; }

DBIO_API int DBSave() { return 1; }

DBIO_API int DBBeginTransaction() { return 1; }

DBIO_API int DBEndTransaction() { return 1; }

DBIO_API int DBAuditIncrement(const char *side, const char *name, ulong value) {
  return 1;
}

DBIO_API int DBAuditGetValue(const char *side, const char *name, ulong *value) {
  *value = 0;
  return 1;
}

DBIO_API int DBAuditGetLifetimeValue(const char *side, const char *name,
                                     ulong *value) {
  *value = 0;
  return 1;
}

DBIO_API int DBAuditClearAudits() { return 1; }

DBIO_API int DBAuditClearLifetimeAudits() { return 1; }

DBIO_API int DBAuditSetValue(const char *side, const char *name, ulong value) {
  return 1;
}

DBIO_API int DBAuditSetLifetimeValue(const char *side, const char *name,
                                     ulong value) {
  return 1;
}

DBIO_API int DBAdjustSetValue(const char *eventName, const char *name,
                              long long value) {
  std::string key = std::string(eventName) + "." + std::string(name);
  adjustValues[key] = value;
  settings[name] = value;
  SaveSettings();
  return 1;
}

DBIO_API int DBAdjustIncrement(const char *eventName, const char *name,
                               long long inc) {
  return 1;
}

DBIO_API int DBAdjustDecrement(const char *eventName, const char *name,
                               long long dec) {
  return 1;
}

DBIO_API int DBAdjustGetValue(const char *eventName, const char *name,
                              long long *value) {
  std::string key = std::string(eventName) + "." + std::string(name);
  auto it = adjustValues.find(key);
  if (it != adjustValues.end()) {
    *value = it->second;
    return 1;
  }

  // check settings file
  if (settings.contains(name)) {
    *value = settings[name].get<long long>();
    return 1;
  } else {
    FILE *f;
    errno_t err = fopen_s(&f, "dbio_adjust_debug.txt", "a");
    if (err == 0) {
      fprintf(f, "DBAdjustGetValue: event=%s name=%s -> %lld (default)\n",
              eventName, name, *value);
      fclose(f);
    }
  }

  *value = 0;
  return 1;
}

DBIO_API int DBAdjustSetStringValue(const char *eventName, const char *name,
                                    const char *value) {
  settings[name] = value;
  SaveSettings();
  return 1;
}

DBIO_API int DBAdjustGetStringValue(const char *eventName, const char *name,
                                    char *value) {
  // check settings file first
  if (settings.contains(name) && settings[name].is_string()) {
    strcpy(value, settings[name].get<std::string>().c_str());
    return 1;
  }

  // hardcoded fallbacks
  if (strcmp(name, "gameLanguage") == 0) {
    strcpy_s(value, 3, "en");
    return 1;
  }
  if (strcmp(name, "menuLanguage") == 0) {
    strcpy_s(value, 3, "en");
    return 1;
  }
  if (strcmp(name, "currencySymbol") == 0) {
    strcpy_s(value, 2, "$");
    return 1;
  }
  if (strcmp(name, "customBorderCategoryName") == 0) {
    strcpy_s(value, 7, "Custom");
    return 1;
  }
  if (strcmp(name, "logoWatermark") == 0) {
    strcpy_s(value, 20, "Puyodead1 was here");
    return 1;
  }

  FILE *f = nullptr;
  errno_t err = fopen_s(&f, "dbio_adjust_string_debug.txt", "a");
  if (f) {
    fprintf(f, "DBAdjustGetStringValue: event=%s name=%s\n", eventName, name);
    fclose(f);
  }
  value[0] = '\0';
  return 1;
}

DBIO_API int DBAdjustClearAdjusts(const char *eventName) { return 1; }

DBIO_API int DBEventAdd(const char *eventName, long long start, long long end) {
  return 1;
}

DBIO_API int DBEventDelete(const char *eventName) { return 1; }

DBIO_API int DBEventChangeStartEnd(const char *eventName, long long start,
                                   long long end) {
  return 1;
}

DBIO_API int DBEventGetCount(long long *count) {
  *count = 0;
  return 1;
}

DBIO_API int DBEventGetEvent(long long index, char *eventName, long long *start,
                             long long *end) {
  eventName[0] = '\0';
  *start = 0;
  *end = 0;
  return 1;
}

DBIO_API int DBBorderAuditGetCount(const char *side, long long *count) {
  *count = 0;
  return 1;
}

DBIO_API int DBBorderAuditGet(const char *side, long long index, char *name,
                              ulong *value) {
  name[0] = '\0';
  *value = 0;
  return 1;
}

DBIO_API int DBBorderAuditGetLifetimeCount(const char *side, long long *count) {
  *count = 0;
  return 1;
}

DBIO_API int DBBorderAuditGetLifetime(const char *side, long long index,
                                      char *name, ulong *value) {
  name[0] = '\0';
  *value = 0;
  return 1;
}

DBIO_API int DBBorderAuditSetValue(const char *side, const char *name,
                                   long long value) {
  return 1;
}

DBIO_API int DBBorderAuditIncrement(const char *side, const char *name,
                                    long long value) {
  return 1;
}

DBIO_API int DBBorderAuditGetValue(const char *side, const char *name,
                                   ulong *value) {
  *value = 0;
  return 1;
}

DBIO_API int DBBorderAuditGetLifetimeValue(const char *side, const char *name,
                                           ulong *value) {
  *value = 0;
  return 1;
}

DBIO_API int DBBorderAuditClearAudits() { return 1; }

DBIO_API int DBBorderAuditClearLifetimeAudits() { return 1; }

DBIO_API int DBBorderAuditSetLifetimeValue(const char *side, const char *name,
                                           long long value) {
  return 1;
}

DBIO_API int DBStickerAuditGetCount(const char *side, long long *count) {
  *count = 0;
  return 1;
}

DBIO_API int DBStickerAuditGet(const char *side, long long index, char *name,
                               ulong *value) {
  name[0] = '\0';
  *value = 0;
  return 1;
}

DBIO_API int DBStickerAuditGetLifetimeCount(const char *side,
                                            long long *count) {
  *count = 0;
  return 1;
}

DBIO_API int DBStickerAuditGetLifetime(const char *side, long long index,
                                       char *name, ulong *value) {
  name[0] = '\0';
  *value = 0;
  return 1;
}

DBIO_API int DBStickerAuditSetValue(const char *side, const char *name,
                                    long long value) {
  return 1;
}

DBIO_API int DBStickerAuditIncrement(const char *side, const char *name,
                                     long long value) {
  return 1;
}

DBIO_API int DBStickerAuditGetValue(const char *side, const char *name,
                                    ulong *value) {
  *value = 0;
  return 1;
}

DBIO_API int DBStickerAuditGetLifetimeValue(const char *side, const char *name,
                                            ulong *value) {
  *value = 0;
  return 1;
}

DBIO_API int DBStickerAuditClearAudits() { return 1; }

DBIO_API int DBStickerAuditClearLifetimeAudits() { return 1; }

DBIO_API int DBStickerAuditSetLifetimeValue(const char *side, const char *name,
                                            long long value) {
  return 1;
}

DBIO_API int DBAssetAdd(long long kind, long long loc, long long type,
                        long long category, const char *path,
                        const char *preview) {
  Asset a;
  a.kind = kind;
  a.loc = loc;
  a.type = type;
  a.category = category;
  a.path = path ? path : "";
  a.preview = preview ? preview : "";
  a.id = nextAssetId++;
  assets.push_back(a);
  return 1;
}

DBIO_API int DBAssetDeleteById(long long id) {
  assets.erase(std::remove_if(assets.begin(), assets.end(),
                              [id](const Asset &a) { return a.id == id; }),
               assets.end());
  return 1;
}

DBIO_API int DBAssetDeleteByPath(const char *path) {
  std::string p = path;
  assets.erase(std::remove_if(assets.begin(), assets.end(),
                              [&p](const Asset &a) { return a.path == p; }),
               assets.end());
  return 1;
}

DBIO_API int DBAssetGetIdFromPath(const char *path, long long *id) {
  std::string p = path;
  for (auto &a : assets) {
    if (a.path == p) {
      *id = a.id;
      return 1;
    }
  }
  *id = -1;
  return 0;
}

DBIO_API int DBAssetGetPathFromId(long long id, char *path) {
  for (auto &a : assets) {
    if (a.id == id) {
      strcpy(path, a.path.c_str());
      return 1;
    }
  }
  path[0] = '\0';
  return 0;
}

DBIO_API int DBAssetGetPreviewFromId(long long id, char *preview) {
  for (auto &a : assets) {
    if (a.id == id) {
      strcpy(preview, a.preview.c_str());
      return 1;
    }
  }
  preview[0] = '\0';
  return 0;
}

DBIO_API int DBAssetGetCount(long long kind, long long loc, long long type,
                             long long category, long long *count) {
  *count = (long long)QueryAssets(kind, loc, type, category).size();
  return 1;
}

DBIO_API int DBAssetGetPath(long long kind, long long loc, long long type,
                            long long category, long long index, char *path) {
  auto r = QueryAssets(kind, loc, type, category);
  if (index >= 0 && index < (long long)r.size()) {
    strcpy(path, r[index]->path.c_str());
    return 1;
  }
  path[0] = '\0';
  return 0;
}

DBIO_API int DBAssetGetPreview(long long kind, long long loc, long long type,
                               long long category, long long index,
                               char *preview) {
  auto r = QueryAssets(kind, loc, type, category);
  if (index >= 0 && index < (long long)r.size()) {
    strcpy(preview, r[index]->preview.c_str());
    return 1;
  }
  preview[0] = '\0';
  return 0;
}

DBIO_API int DBAssetGetId(long long kind, long long loc, long long type,
                          long long category, long long index, long long *id) {
  auto r = QueryAssets(kind, loc, type, category);
  if (index >= 0 && index < (long long)r.size()) {
    *id = r[index]->id;
    return 1;
  }
  *id = -1;
  return 0;
}

DBIO_API int DBAssetGetEventEnabled(long long kind, long long loc,
                                    long long type, long long category,
                                    long long index, const char *eventName,
                                    long long *enabled) {
  *enabled = 1;
  return 1;
}

DBIO_API int DBAssetEventGetCount(long long kind, long long loc, long long type,
                                  long long category, const char *eventName,
                                  long long *count) {
  *count = (long long)QueryAssets(kind, loc, type, category).size();
  return 1;
}

DBIO_API int DBAssetEventGetPath(long long kind, long long loc, long long type,
                                 long long category, long long index,
                                 const char *eventName, char *path) {
  auto r = QueryAssets(kind, loc, type, category);
  if (index >= 0 && index < (long long)r.size()) {
    strcpy(path, r[index]->path.c_str());
    return 1;
  }
  path[0] = '\0';
  return 0;
}

DBIO_API int DBAssetEventGetPreview(long long kind, long long loc,
                                    long long type, long long category,
                                    long long index, const char *eventName,
                                    char *preview) {
  auto r = QueryAssets(kind, loc, type, category);
  if (index >= 0 && index < (long long)r.size()) {
    strcpy(preview, r[index]->preview.c_str());
    return 1;
  }
  preview[0] = '\0';
  return 0;
}

} // extern "C"

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call,
                      LPVOID lpReserved) {
  if (ul_reason_for_call == DLL_PROCESS_ATTACH)
    LoadSettings();
  return TRUE;
}