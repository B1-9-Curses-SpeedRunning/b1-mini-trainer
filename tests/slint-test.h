// Included inside SlintView::bridge in disposable recorder builds only.
if (msg == WM_GETTEXT && wp >= 4096 && wp <= 4096 + Profile) {
    auto s = wide(view.values->row_data(wp - 4096).value());
    return lstrcpynW(reinterpret_cast<wchar_t*>(lp), s.c_str(), int(wp)) ? s.size() : 0;
}
if (msg == WM_COPYDATA) {
    auto& item = *reinterpret_cast<COPYDATASTRUCT*>(lp);
    if (item.dwData > Profile || !item.lpData || item.cbData > 512 || item.cbData % 2) return 0;
    // Match WM_SETTEXT in the original test, including invalid values that bypass typing filters.
    view.trainer.changeInput(Field(item.dwData), std::wstring(static_cast<wchar_t*>(item.lpData), item.cbData / 2), false);
    view.syncValues();
    return 1;
}
if (msg == WM_APP + 1 && wp <= Profile)
    return view.lists->row_data(wp).value()->row_count();
if (msg == WM_APP + 2 && wp <= Profile) {
    auto item = view.lists->row_data(wp).value()->row_data(lp);
    if (!item) return 0;
    view.client.invoke_edit(int(wp), *item, true);
    return 1;
}
if (msg == WM_COMMAND) {
    constexpr int actions[] = {1003,1005,1008,1017,1013,1015,1025};
    constexpr int add[] = {1041,1043,1045,1047,1050,1052,1038,1055};
    constexpr int remove[] = {1042,1044,1046,1049,1051,1053,1039,1056};
    for (int i = 0; i < ActionCount; ++i)
        if (wp == actions[i]) view.client.invoke_perform(i);
    for (int i = 0; i < Profile; ++i)
        if (wp == add[i] || wp == remove[i]) view.client.invoke_favorite(i, wp == remove[i]);
    if (wp == 1020 || wp == 1022) view.ui->invoke_profile(wp == 1022);
    if (wp == 1001) view.client.invoke_shortcut(Attack, false);
    return 0;
}
if (msg == WM_APP + 3) {
    if (view.dialog != (wp == IDOK ? Notice : Confirm)) return 0;
    view.ui->invoke_answer(wp != IDNO);
    return 1;
}
if (msg == WM_APP + 4) {
    if (!view.trainer.initialize()) return 0;
    view.syncValues();
    return view.trainer.choices(Atk).size();
}
