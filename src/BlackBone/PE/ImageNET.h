#pragma once
#include "../Config.h"
#ifdef COMPILER_MSVC
#ifndef BLACKBONE_MINIMAL

#include "../Include/Winheaders.h"

#include <map>

#if _MSC_VER >= 1920
    #include <string>
#endif

#pragma warning(push)
#pragma warning(disable : 4091)
#include "cor.h"
#include <atlbase.h>
#pragma warning(pop)

namespace blackbone
{

/// <summary>
/// .NET metadata parser
/// </summary>
class ImageNET
{
public:
    using mapMethodRVA = std::map<std::pair<std::wstring, std::wstring>, uintptr_t>;

public:
    BLACKBONE_API ImageNET(void);
    BLACKBONE_API ~ImageNET(void);

    BLACKBONE_API bool Init( const std::wstring& path );
    BLACKBONE_API bool Parse( mapMethodRVA* methods = nullptr );
    BLACKBONE_API static std::wstring GetImageRuntimeVer( const wchar_t* ImagePath );

private:
    std::wstring _path;
    mapMethodRVA _methods;

    CComPtr<IMetaDataDispenserEx>    _pMetaDisp;
    CComPtr<IMetaDataImport>         _pMetaImport;
    CComPtr<IMetaDataAssemblyImport> _pAssemblyImport;
};

}

#endif // !BLACKBONE_MINIMAL
#endif // COMPILER_MSVC
