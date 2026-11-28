# Agent instructions

## Copy firmware to Windows (WSL2)

After every successful firmware build, if running in WSL2 (`grep -qi microsoft /proc/version`), copy the compiled `.bin` to the Windows host's Downloads folder, so it can be flashed from Windows. Run from the repo root, replacing the file name with the one just built:

```sh
win_home="$(wslpath "$(cmd.exe /c 'echo %USERPROFILE%' 2>/dev/null | tr -d '\r')")"
cp keychron_k3_pro_iso_rgb_kitsunekyo.bin "$win_home/Downloads/"
```

Overwriting an older build of the same name is fine. Tell the user the destination path. If the build failed, do not copy: the `.bin` in the repo root may be stale.
