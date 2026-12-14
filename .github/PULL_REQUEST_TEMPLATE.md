## Ringkasan Perubahan
Jelaskan secara singkat perubahan yang dilakukan pada Pull Request ini.

## Jenis Perubahan
- [ ] Perbaikan bug (`fix`)
- [ ] Fitur / strategi baru (`feat`)
- [ ] Refaktorisasi kode (`refactor`)
- [ ] Pembaruan dokumentasi (`docs`)
- [ ] Pemeliharaan repositori (`chore`)

## Subsistem yang Diubah
- (sebutkan folder/modul yang dimodifikasi)

## Checklist Verifikasi
- [ ] Tidak ada folder `.venv/`, `tf_env/`, `bin/`, `obj/`, `java/`, `build/`, atau kredensial yang ikut ter-commit.
- [ ] Firmware Arduino Mega/Nano berhasil dikompilasi tanpa error (jika mengubah `.ino`).
- [ ] BaseStation `.NET 8` berhasil di-build dengan `dotnet build` (jika mengubah C#).
- [ ] Keselamatan penendang solenoid (`berhenti_isi()`) dan inisialisasi PWM motor `0` sebelum enable sudah dipastikan.
- [ ] `readme.md` / `RISET.MD` / `CHANGELOG.md` sudah diperbarui bila relevan.
