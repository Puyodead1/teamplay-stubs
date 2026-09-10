#pragma once
#include <Windows.h>

#ifdef DBIO_EXPORTS
#define DBIO_API __declspec(dllexport)
#else
#define DBIO_API __declspec(dllimport)
#endif

typedef unsigned int uint;
typedef unsigned long long ulong;

extern "C" {

	DBIO_API int DBInit(const char* dbPath);
	DBIO_API int DBShutdown();
	DBIO_API int DBSave();
	DBIO_API int DBBeginTransaction();
	DBIO_API int DBEndTransaction();
	DBIO_API int DBAuditIncrement(const char* side, const char* name, ulong value);
	DBIO_API int DBAuditGetValue(const char* side, const char* name, ulong* value);
	DBIO_API int DBAuditGetLifetimeValue(const char* side, const char* name, ulong* value);
	DBIO_API int DBAuditClearAudits();
	DBIO_API int DBAuditClearLifetimeAudits();
	DBIO_API int DBAuditSetValue(const char* side, const char* name, ulong value);
	DBIO_API int DBAuditSetLifetimeValue(const char* side, const char* name, ulong value);
	DBIO_API int DBAdjustSetValue(const char* eventName, const char* name, long long value);
	DBIO_API int DBAdjustIncrement(const char* eventName, const char* name, long long inc);
	DBIO_API int DBAdjustDecrement(const char* eventName, const char* name, long long dec);
	DBIO_API int DBAdjustGetValue(const char* eventName, const char* name, long long* value);
	DBIO_API int DBAdjustSetStringValue(const char* eventName, const char* name, const char* value);
	DBIO_API int DBAdjustGetStringValue(const char* eventName, const char* name, char* value);
	DBIO_API int DBAdjustClearAdjusts(const char* eventName);
	DBIO_API int DBEventAdd(const char* eventName, long long start, long long end);
	DBIO_API int DBEventDelete(const char* eventName);
	DBIO_API int DBEventChangeStartEnd(const char* eventName, long long start, long long end);
	DBIO_API int DBEventGetCount(long long* count);
	DBIO_API int DBEventGetEvent(long long index, char* eventName, long long* start, long long* end);
	DBIO_API int DBBorderAuditGetCount(const char* side, long long* count);
	DBIO_API int DBBorderAuditGet(const char* side, long long index, char* name, ulong* value);
	DBIO_API int DBBorderAuditGetLifetimeCount(const char* side, long long* count);
	DBIO_API int DBBorderAuditGetLifetime(const char* side, long long index, char* name, ulong* value);
	DBIO_API int DBBorderAuditSetValue(const char* side, const char* name, long long value);
	DBIO_API int DBBorderAuditIncrement(const char* side, const char* name, long long value);
	DBIO_API int DBBorderAuditGetValue(const char* side, const char* name, ulong* value);
	DBIO_API int DBBorderAuditGetLifetimeValue(const char* side, const char* name, ulong* value);
	DBIO_API int DBBorderAuditClearAudits();
	DBIO_API int DBBorderAuditClearLifetimeAudits();
	DBIO_API int DBBorderAuditSetLifetimeValue(const char* side, const char* name, long long value);
	DBIO_API int DBStickerAuditGetCount(const char* side, long long* count);
	DBIO_API int DBStickerAuditGet(const char* side, long long index, char* name, ulong* value);
	DBIO_API int DBStickerAuditGetLifetimeCount(const char* side, long long* count);
	DBIO_API int DBStickerAuditGetLifetime(const char* side, long long index, char* name, ulong* value);
	DBIO_API int DBStickerAuditSetValue(const char* side, const char* name, long long value);
	DBIO_API int DBStickerAuditIncrement(const char* side, const char* name, long long value);
	DBIO_API int DBStickerAuditGetValue(const char* side, const char* name, ulong* value);
	DBIO_API int DBStickerAuditGetLifetimeValue(const char* side, const char* name, ulong* value);
	DBIO_API int DBStickerAuditClearAudits();
	DBIO_API int DBStickerAuditClearLifetimeAudits();
	DBIO_API int DBStickerAuditSetLifetimeValue(const char* side, const char* name, long long value);
	DBIO_API int DBAssetAdd(long long kind, long long loc, long long type, long long category, const char* path, const char* preview);
	DBIO_API int DBAssetDeleteById(long long id);
	DBIO_API int DBAssetDeleteByPath(const char* path);
	DBIO_API int DBAssetGetIdFromPath(const char* path, long long* id);
	DBIO_API int DBAssetGetPathFromId(long long id, char* path);
	DBIO_API int DBAssetGetPreviewFromId(long long id, char* preview);
	DBIO_API int DBAssetGetEnabledFromId(long long id, const char* eventName, long long* enabled);
	DBIO_API int DBAssetSetEnabledFromId(long long id, const char* eventName, long long enabled);
	DBIO_API int DBAssetGetCount(long long kind, long long loc, long long type, long long category, long long* count);
	DBIO_API int DBAssetGetPath(long long kind, long long loc, long long type, long long category, long long index, char* path);
	DBIO_API int DBAssetGetPreview(long long kind, long long loc, long long type, long long category, long long index, char* preview);
	DBIO_API int DBAssetGetId(long long kind, long long loc, long long type, long long category, long long index, long long* id);
	DBIO_API int DBAssetGetEventEnabled(long long kind, long long loc, long long type, long long category, long long index, const char* eventName, long long* enabled);
	DBIO_API int DBAssetEventGetCount(long long kind, long long loc, long long type, long long category, const char* eventName, long long* count);
	DBIO_API int DBAssetEventGetPath(long long kind, long long loc, long long type, long long category, long long index, const char* eventName, char* path);
	DBIO_API int DBAssetEventGetPreview(long long kind, long long loc, long long type, long long category, long long index, const char* eventName, char* preview);

} // extern "C"