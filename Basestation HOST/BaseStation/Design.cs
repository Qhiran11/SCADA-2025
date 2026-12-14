using System;
using System.Net.NetworkInformation;
using System.Net.Sockets;
using System.Windows.Forms;
using BaseStation;

namespace design
{
    class transparantItem1
    {
        
        public string GetWifiIpAddress()
        {
            string ipAddress = string.Empty;

            try
            {
                foreach (NetworkInterface networkInterface in NetworkInterface.GetAllNetworkInterfaces())
                {
                    // Memeriksa apakah ini adalah koneksi Wi-Fi yang aktif
                    if (networkInterface.OperationalStatus == OperationalStatus.Up &&
                        networkInterface.NetworkInterfaceType == NetworkInterfaceType.Wireless80211)
                    {
                        // Mendapatkan alamat IP
                        IPInterfaceProperties ipProperties = networkInterface.GetIPProperties();
                        foreach (UnicastIPAddressInformation address in ipProperties.UnicastAddresses)
                        {
                            // Pilih alamat IPv4
                            if (address.Address.AddressFamily == System.Net.Sockets.AddressFamily.InterNetwork)
                            {
                                ipAddress = address.Address.ToString();
                                break;
                            }
                        }
                    }
                }
            }
            catch (Exception ex)
            {
                MessageBox.Show("Terjadi kesalahan saat mengambil alamat IP: " + ex.Message);
            }

            return ipAddress; // Mengembalikan alamat IP v4
        }

        // Fungsi untuk mengecek status koneksi Wi-Fi
        public bool IsWifiConnected()
        {
            try
            {
                // Cek koneksi jaringan Wi-Fi
                foreach (NetworkInterface networkInterface in NetworkInterface.GetAllNetworkInterfaces())
                {
                    if (networkInterface.OperationalStatus == OperationalStatus.Up &&
                        networkInterface.NetworkInterfaceType == NetworkInterfaceType.Wireless80211)
                    {
                        return true; // Terhubung ke Wi-Fi
                    }
                }
            }
            catch (Exception ex)
            {
                Console.WriteLine($"Terjadi kesalahan: {ex.Message}");
            }

            return false; // Tidak terhubung ke Wi-Fi
        }

        public string ipv4;
        
        public void MonitorWifiConnection()
        {
            while (true)
            {
                if (IsWifiConnected())
                {
                    ipv4 = GetWifiIpAddress();
                    
                }
                else
                {
                    ipv4 = "0.0.0.0";
                }

                Thread.Sleep(3000);
            }
        }

    }
}
