// PasswordMasterDialog.cpp

#include "StdAfx.h"

// **************** NanaZip Modification Start ****************
#include "PasswordMasterDialog.h"

#include "LangUtils.h"
#include "resourceGui.h"

#ifdef LANG
static const UInt32 kLangIDs[] =
{
  IDT_PM_PASSWORD_ENTER,
  IDT_PM_PASSWORD2,
  IDX_PM_SHOW
};
#endif

void CPasswordMasterDialog::ReadControls()
{
  _passwordEdit.GetText(Password);
  ShowPassword = IsButtonCheckedBool(IDX_PM_SHOW);
}

void CPasswordMasterDialog::SetTextSpec()
{
  _passwordEdit.SetPasswordChar(ShowPassword ? 0 : TEXT('*'));
  _password2Edit.SetPasswordChar(ShowPassword ? 0 : TEXT('*'));
}

bool CPasswordMasterDialog::OnInit()
{
  #ifdef LANG
  LangSetDlgItems(*this, kLangIDs, ARRAY_SIZE(kLangIDs));
  #endif
  if (Mode == kUnlock)
  {
    SetText(LangString(IDS_PM_UNLOCK_TITLE).Ptr());
    SetItemText(IDT_PM_INFO, LangString(IDS_PM_UNLOCK_INFO).Ptr());
    ShowItem_Bool(IDT_PM_PASSWORD2, false);
    ShowItem_Bool(IDE_PM_PASSWORD2, false);
  }
  else
  {
    SetText(LangString(IDS_PM_SET_TITLE).Ptr());
    SetItemText(IDT_PM_INFO, LangString(IDS_PM_SET_INFO).Ptr());
  }
  _passwordEdit.Attach(GetItem(IDE_PM_PASSWORD));
  _password2Edit.Attach(GetItem(IDE_PM_PASSWORD2));
  CheckButton(IDX_PM_SHOW, ShowPassword);
  SetTextSpec();
  return CModalDialog::OnInit();
}

bool CPasswordMasterDialog::OnButtonClicked(int buttonID, HWND buttonHWND)
{
  if (buttonID == IDX_PM_SHOW)
  {
    ReadControls();
    SetTextSpec();
    return true;
  }
  return CDialog::OnButtonClicked(buttonID, buttonHWND);
}

void CPasswordMasterDialog::OnOK()
{
  ReadControls();
  if (Mode == kSet)
  {
    UString password2;
    _password2Edit.GetText(password2);
    if (password2 != Password)
    {
      ::MessageBoxW(*this, LangString(IDS_PM_MISMATCH).Ptr(), L"NanaZip", MB_ICONWARNING);
      return;
    }
  }
  CModalDialog::OnOK();
}
// **************** NanaZip Modification End ****************
