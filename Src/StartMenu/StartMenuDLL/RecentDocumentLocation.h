#pragma once

#include <shlobj.h>
#include <shlwapi.h>
#include <atlbase.h>

// Return an owned target PIDL for a Recent Documents shortcut, or NULL to
// preserve the original item. Do not resolve, execute or modify the link.
inline PIDLIST_ABSOLUTE GetRecentDocumentTarget(PCIDLIST_ABSOLUTE item, bool recentDocuments)
{
	if (!recentDocuments || !item)
		return NULL;

	wchar_t path[MAX_PATH];
	if (!SHGetPathFromIDListW(item,path) || _wcsicmp(PathFindExtensionW(path),L".lnk")!=0)
		return NULL;

	CComPtr<IShellLinkW> link;
	if (FAILED(link.CoCreateInstance(CLSID_ShellLink)))
		return NULL;

	CComQIPtr<IPersistFile> file(link);
	if (!file || FAILED(file->Load(path,STGM_READ)))
		return NULL;

	PIDLIST_ABSOLUTE target=NULL;
	if (FAILED(link->GetIDList(&target)))
	{
		if (target)
			ILFree(target);
		return NULL;
	}
	return target;
}
