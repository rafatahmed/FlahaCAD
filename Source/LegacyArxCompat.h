#pragma once

// ObjectARX 2018 requires UTF-16 (ACHAR) strings.  The legacy source still
// emits many diagnostic messages as ANSI CString/char values.  Keep that
// conversion at the output boundary while the drawing-data APIs are ported.

#include <stdio.h>
#include <string.h>
#include <vector>

inline const char* LegacyAcutPrintfArgument(const CString& value)
{
    return value.GetString();
}

// Copy only when the entire source fits. This accepts array references so the
// destination capacity cannot be omitted accidentally.
template <size_t bufferSize>
inline bool LegacyTryCopy(char (&destination)[bufferSize], const char* source)
{
    if (source == NULL) {
        destination[0] = '\0';
        return true;
    }

    const size_t sourceLength = ::strlen(source);
    if (sourceLength >= bufferSize)
        return false;

    ::memcpy(destination, source, sourceLength + 1U);
    return true;
}

template <size_t bufferSize>
inline bool LegacyTryCopy(char (&destination)[bufferSize], const CString& source)
{
    return LegacyTryCopy(destination, source.GetString());
}

template <size_t bufferSize>
inline bool LegacyTryCopy(char (&destination)[bufferSize], const ACHAR* source)
{
    if (source == NULL) {
        destination[0] = '\0';
        return true;
    }

    const int requiredSize = WideCharToMultiByte(CP_ACP, 0, source, -1, NULL,
                                                  0, NULL, NULL);
    if (requiredSize <= 0 || static_cast<size_t>(requiredSize) > bufferSize)
        return false;

    return WideCharToMultiByte(CP_ACP, 0, source, -1, destination,
                               static_cast<int>(bufferSize), NULL, NULL) != 0;
}

class LegacyAChar
{
public:
    explicit LegacyAChar(const char* value)
    {
        if (value == NULL)
            return;
        const int count = MultiByteToWideChar(CP_ACP, 0, value, -1, NULL, 0);
        if (count > 0) {
            m_value.resize(static_cast<size_t>(count));
            MultiByteToWideChar(CP_ACP, 0, value, -1, m_value.data(), count);
        }
    }

    explicit LegacyAChar(const CString& value) : LegacyAChar(value.GetString())
    {
    }

    const ACHAR* get() const { return m_value.empty() ? NULL : m_value.data(); }

private:
    std::vector<ACHAR> m_value;
};

inline CString LegacyCStringFromAChar(const ACHAR* value)
{
    if (value == NULL)
        return CString();

    const int count = WideCharToMultiByte(CP_ACP, 0, value, -1, NULL, 0,
                                           NULL, NULL);
    std::vector<char> ansi(static_cast<size_t>(count));
    WideCharToMultiByte(CP_ACP, 0, value, -1, ansi.data(), count, NULL, NULL);
    return CString(ansi.data());
}

inline ACHAR* LegacyResbufString(const char* value)
{
    LegacyAChar wideValue(value);
    ACHAR* copy = NULL;
    if (wideValue.get() != NULL)
        acutNewString(wideValue.get(), copy);
    return copy;
}

template <typename T>
inline const T& LegacyAcutPrintfArgument(const T& value)
{
    return value;
}

template <typename... Args>
inline int LegacyAcutPrintf(const char* format, const Args&... args)
{
    if (format == NULL)
        return -1;

    const int charCount = _scprintf(format, LegacyAcutPrintfArgument(args)...);
    if (charCount < 0)
        return -1;

    std::vector<char> ansi(static_cast<size_t>(charCount) + 1U);
    if (sprintf_s(ansi.data(), ansi.size(), format,
                  LegacyAcutPrintfArgument(args)...) < 0)
        return -1;

    const int wideCount = MultiByteToWideChar(CP_ACP, 0, ansi.data(), -1,
                                               NULL, 0);
    if (wideCount == 0)
        return -1;

    std::vector<ACHAR> wide(static_cast<size_t>(wideCount));
    if (MultiByteToWideChar(CP_ACP, 0, ansi.data(), -1, wide.data(),
                            wideCount) == 0)
        return -1;

    return ::acutPrintf(ACRX_T("%s"), wide.data());
}

template <typename... Args>
inline int LegacyAcutPrintf(const CString& format, const Args&... args)
{
    return LegacyAcutPrintf(format.GetString(), args...);
}

template <typename... Args>
inline int LegacyAcutPrintf(const ACHAR* format, const Args&... args)
{
    return ::acutPrintf(format, args...);
}

template <size_t bufferSize>
inline int LegacyAdsRtos(ads_real value, int unit, int precision,
                         char (&buffer)[bufferSize])
{
    ACHAR wideBuffer[bufferSize] = {};
    const int status = ::acdbRToS(value, unit, precision, wideBuffer,
                                  bufferSize);
    if (status != RTNORM)
        return status;

    return WideCharToMultiByte(CP_ACP, 0, wideBuffer, -1, buffer,
                               static_cast<int>(bufferSize), NULL, NULL) == 0
               ? RTERROR
               : RTNORM;
}

inline int LegacyAdsSsLength(const ads_name selectionSet, long* length)
{
    if (length == NULL)
        return RTERROR;

    Adesk::Int32 result = 0;
    const int status = ::acedSSLength(selectionSet, &result);
    if (status == RTNORM)
        *length = static_cast<long>(result);
    return status;
}

inline int LegacyAcedEntSel(const char* prompt, ads_name entity, ads_point point)
{
    LegacyAChar widePrompt(prompt);
    return ::acedEntSel(widePrompt.get(), entity, point);
}

inline int LegacyAcedSSGet(const char* mode, const void* point1,
                           const void* point2, const resbuf* filter,
                           ads_name selectionSet)
{
    LegacyAChar wideMode(mode);
    return ::acedSSGet(wideMode.get(), point1, point2, filter, selectionSet);
}

inline int LegacyAcedInitGet(int flags, const char* keywords)
{
    LegacyAChar wideKeywords(keywords);
    return ::acedInitGet(flags, wideKeywords.get());
}

inline int LegacyAcedAlert(const char* message)
{
    LegacyAChar wideMessage(message);
    return ::acedAlert(wideMessage.get());
}

inline int LegacyAcedGetPoint(const ads_point basePoint, const char* prompt,
                              ads_point result)
{
    LegacyAChar widePrompt(prompt);
    return ::acedGetPoint(basePoint, widePrompt.get(), result);
}

inline int LegacyAcedGetReal(const char* prompt, ads_real* result)
{
    LegacyAChar widePrompt(prompt);
    return ::acedGetReal(widePrompt.get(), result);
}

template <size_t bufferSize>
inline int LegacyAdsGetString(int cronly, const char* prompt,
                              char (&result)[bufferSize])
{
    LegacyAChar widePrompt(prompt);
    ACHAR wideResult[bufferSize] = {};
    const int status = ::acedGetString(cronly, widePrompt.get(), wideResult,
                                       bufferSize);
    if (status != RTNORM)
        return status;
    return WideCharToMultiByte(CP_ACP, 0, wideResult, -1, result,
                               static_cast<int>(bufferSize), NULL, NULL) == 0
               ? RTERROR
               : RTNORM;
}

template <size_t bufferSize>
inline int LegacyAdsGetKword(const char* prompt, char (&result)[bufferSize])
{
    LegacyAChar widePrompt(prompt);
    ACHAR wideResult[bufferSize] = {};
    const int status = ::acedGetKword(widePrompt.get(), wideResult, bufferSize);
    if (status != RTNORM)
        return status;
    return WideCharToMultiByte(CP_ACP, 0, wideResult, -1, result,
                               static_cast<int>(bufferSize), NULL, NULL) == 0
               ? RTERROR
               : RTNORM;
}

inline int LegacyAdsGetDist(const ads_point basePoint, const char* prompt,
                            ads_real* result)
{
    LegacyAChar widePrompt(prompt);
    return ::acedGetDist(basePoint, widePrompt.get(), result);
}

inline int LegacyAdsGetDist(const ads_point basePoint, const CString& prompt,
                            ads_real* result)
{
    return LegacyAdsGetDist(basePoint, prompt.GetString(), result);
}

inline int LegacyAdsDefun(const char* functionName, int functionCode)
{
    LegacyAChar wideName(functionName);
    return ::acedDefun(wideName.get(), functionCode);
}

inline resbuf* LegacyAdsTblSearch(const char* tableName, const char* symbol,
                                  int setNext)
{
    LegacyAChar wideTable(tableName);
    LegacyAChar wideSymbol(symbol);
    return ::acdbTblSearch(wideTable.get(), wideSymbol.get(), setNext);
}

inline int LegacyAcedGetVar(const char* variableName, resbuf* result)
{
    LegacyAChar wideName(variableName);
    return ::acedGetVar(wideName.get(), result);
}

inline int LegacyAcedSetVar(const char* variableName, const resbuf* value)
{
    LegacyAChar wideName(variableName);
    return ::acedSetVar(wideName.get(), value);
}

inline int LegacyAcdbRegApp(const char* applicationName)
{
    LegacyAChar wideName(applicationName);
    return ::acdbRegApp(wideName.get());
}

template <typename Entity>
inline Acad::ErrorStatus LegacySetLayer(Entity* entity, const char* layerName)
{
    LegacyAChar wideLayer(layerName);
    return entity->setLayer(wideLayer.get());
}

inline resbuf* LegacyXData(const AcDbObject* object, const char* applicationName)
{
    LegacyAChar wideName(applicationName);
    return object->xData(wideName.get());
}

template <typename... Args>
inline auto LegacyDictionaryGetAt(AcDbDictionary* dictionary, const CString& key,
                                  Args&&... args)
    -> decltype(dictionary->getAt(static_cast<const ACHAR*>(NULL), args...))
{
    LegacyAChar wideKey(key.GetString());
    return dictionary->getAt(wideKey.get(), args...);
}

template <typename... Args>
inline auto LegacyDictionarySetAt(AcDbDictionary* dictionary, const CString& key,
                                  Args&&... args)
    -> decltype(dictionary->setAt(static_cast<const ACHAR*>(NULL), args...))
{
    LegacyAChar wideKey(key.GetString());
    return dictionary->setAt(wideKey.get(), args...);
}

template <typename... Args>
inline auto LegacyDictionaryRemove(AcDbDictionary* dictionary, const CString& key,
                                   Args&&... args)
    -> decltype(dictionary->remove(static_cast<const ACHAR*>(NULL), args...))
{
    LegacyAChar wideKey(key.GetString());
    return dictionary->remove(wideKey.get(), args...);
}

inline Acad::ErrorStatus LegacyAddCommand(
    AcEdCommandStack* commandStack, const char* groupName,
    const char* globalName, const char* localName, Adesk::Int32 commandFlags,
    AcRxFunctionPtr function, AcEdUIContext* context = NULL, int commandUI = -1,
    const AcRxResourceInstance& resource = AcRxResourceInstance::empty(),
    AcEdCommand** command = NULL)
{
    LegacyAChar wideGroup(groupName);
    LegacyAChar wideGlobal(globalName);
    LegacyAChar wideLocal(localName);
    return commandStack->addCommand(wideGroup.get(), wideGlobal.get(),
                                    wideLocal.get(), commandFlags, function,
                                    context, commandUI, resource, command);
}

// adsmigr.h maps these legacy spellings directly to UTF-16 APIs.  Preserve
// their ANSI-buffer and long-pointer call contracts through typed adapters.
#undef ads_rtos
#define ads_rtos LegacyAdsRtos
#undef ads_sslength
#define ads_sslength LegacyAdsSsLength

#define acedEntSel LegacyAcedEntSel
#define acedSSGet LegacyAcedSSGet
#define acedInitGet LegacyAcedInitGet
#define acedAlert LegacyAcedAlert
#define acedGetPoint LegacyAcedGetPoint
#define acedGetReal LegacyAcedGetReal
#define acedGetVar LegacyAcedGetVar
#define acedSetVar LegacyAcedSetVar
#define acdbRegApp LegacyAcdbRegApp
#undef ads_getstring
#define ads_getstring LegacyAdsGetString
#undef ads_getkword
#define ads_getkword LegacyAdsGetKword
#undef ads_getdist
#define ads_getdist LegacyAdsGetDist
#undef ads_defun
#define ads_defun LegacyAdsDefun
#undef ads_tblsearch
#define ads_tblsearch LegacyAdsTblSearch
