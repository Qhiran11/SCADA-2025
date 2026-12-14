// void setup() {
//   // Memulai komunikasi serial ke komputer (USB)
//   Serial.begin(9600);
  
//   // Memulai komunikasi serial ke modul telemetri
//   // Baud rate 57600 adalah default umum untuk modul ini
//   Serial1.begin(57600); 

//   Serial.println("Monitoring data dari Modul Telemetri...");
// }


// int nilai_satu;
// int nilai_dua;

// void loop() {
//   // Jika ada data yang masuk dari modul telemetri...
//   if (Serial1.available()) {
//     // ================== PERUBAHAN DIMULAI DI SINI ==================

//     // 1. Baca seluruh string sampai menemukan karakter newline ('\n')
//     String dataMasuk = Serial1.readStringUntil('\n');
    
//     // 2. Cari posisi karakter koma (',')
//     int posisiKoma = dataMasuk.indexOf(',');
    
//     // 3. Pastikan koma ditemukan untuk menghindari error
//     if (posisiKoma > 0) {
//       // Ambil bagian string sebelum koma
//       String string_satu = dataMasuk.substring(0, posisiKoma);
      
//       // Ambil bagian string setelah koma
//       String string_dua = dataMasuk.substring(posisiKoma + 1);
      
//       // 4. Ubah string menjadi integer dan simpan ke variabel
//       nilai_satu = string_satu.toInt();
//       nilai_dua = string_dua.toInt();
      
//       // 5. Tampilkan hasilnya di Serial Monitor untuk verifikasi
//       Serial.print("Data berhasil dipisah -> Nilai 1: ");
//       Serial.print(nilai_satu);
//       Serial.print(", Nilai 2: ");
//       Serial.println(nilai_dua);

//       // Sekarang Anda bisa menggunakan variabel nilai_satu dan nilai_dua
//       // untuk mengontrol motor atau komponen lainnya.
//       // Contoh:
//       // analogWrite(pinMotorKiri, nilai_satu);
//       // analogWrite(pinMotorKanan, nilai_dua);
//     }
//     // =================== PERUBAHAN SELESAI DI SINI ===================
//   }
// }