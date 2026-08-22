#ifndef _SYSTEMREGISTRYMANAGER_H
#define _SYSTEMREGISTRYMANAGER_H

class CSystemRegistryManager
{
public:
	CSystemRegistryManager(const CStringArray& arrayRegisteredCmds);
	virtual ~CSystemRegistryManager();
public:
	// Open-source builds do not require activation or a license provider.
	virtual BOOL						IsCurInstallationOK();
	virtual const char* GetLicenseInfo() const;
	bool				ResetLicenseRelatedData();
	bool				GetResetLicenseFlag() const { return m_bResetLicenseInfo;}

protected:
	CString _MakeRegDBKey();
	BOOL	_IsRegDBOk(const CString& strRegDBKey, CString& strAuthCode);
	BOOL	_IsActivatedBefore(const CString& strRegDBKey, CString& strActCode);
	BOOL	MakeDemandLoadCompatible(const CStringArray& strArrayCmds);
	
protected:
	virtual BOOL GetActivationData();
	virtual void _Activate(const CString& strACode, const CString& strRegDBKey);
protected:
	const CStringArray&		m_arrayRegisteredCmds;
	CString					m_strLicenseInfo;
	bool					m_bResetLicenseInfo;
};

#endif//_SYSTEMREGISTRYMANAGER_H
