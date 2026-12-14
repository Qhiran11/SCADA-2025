using design;
using System;
using System.Collections.Generic;
using System.IO;
using System.Net.Sockets;
using System.Threading;
using System.Windows.Forms;

namespace BaseStation
{
    public partial class Training1 : Form
    {
        private TcpClient client1;
        private TcpClient client2;
        private List<TcpClient> connectedClients;
        private Base_Station baseStationForm;
        transparantItem1 TI = new transparantItem1();
        private Thread wifiMonitorThread;

        public Training1(List<TcpClient> clients, Base_Station baseStationForm)
        {
            InitializeComponent();
            this.connectedClients = clients;

            // Assign client1 and client2 if available
            if (connectedClients.Count > 0)
                client1 = connectedClients[0];
            if (connectedClients.Count > 1)
                client2 = connectedClients[1];
            
            this.baseStationForm = baseStationForm;

            wifiMonitorThread = new Thread(MonitorWifiConnection);
            wifiMonitorThread.Start();
            status_koneksi();
        }

        private void Training1_Load(object sender, EventArgs e)
        {
            CenterLabel5();
            kanan.Image = RotateImage1(kanan.Image);
            kiri.Image = RotateImage2(kiri.Image);
            belakang.Image = RotateImage3(belakang.Image);
            
            status_koneksi();

            // Inisialisasi objek UI
            InitializeObject(panel1, pictureField);
            InitializeObject(robot1Pic, pictureField);
            InitializeObject(ROBOT_1, pictureField);
            InitializeObject(train1, pictureField);
            InitializeObject(segitiga, pictureField);
            InitializeObject(kotak, pictureField);
            InitializeObject(X, pictureField);
            InitializeObject(bulat, pictureField);


        }
        private void MonitorWifiConnection()
        {
            while (true)
            {
                if (TI.IsWifiConnected())
                {
                    Invoke((MethodInvoker)delegate
                    {
                        string ipv4 = TI.GetWifiIpAddress();
                        ip.Text = "\"" + ipv4 + "\"";

                        status_koneksi();
                    });
                }
                else
                {
                    Invoke((MethodInvoker)delegate
                    {
                        ip.Text = "\"0.0.0.0\"";

                        status_koneksi();
                    });
                }

                Thread.Sleep(3000);
                if (client1 == null)
                {
                    MessageBox.Show("Klien 1 Terputus");
                    this.Hide();
                    baseStationForm.Show();
                }
            }
        }



        private bool isButtonHeld = false; // Flag untuk mendeteksi apakah tombol ditekan

        private void depan_MouseDown(object sender, MouseEventArgs e)
        {
            isButtonHeld = true;
            Task.Run(() =>
            {
                while (isButtonHeld)
                {
                    SendModeCommand("maju");
                    Thread.Sleep(100); // Interval pengiriman perintah (sesuaikan sesuai kebutuhan)
                }
            });
        }

        private void depan_MouseUp(object sender, MouseEventArgs e)
        {
            isButtonHeld = false; // Menghentikan pengiriman perintah
        }

        // Metode untuk mengirimkan perintah (contoh implementasi)



        private void belakang_MouseDown(object sender, MouseEventArgs e)
        {
            isButtonHeld = true;
            Task.Run(() =>
            {
                while (isButtonHeld)
                {
                    SendModeCommand("mundur");
                    Thread.Sleep(100); // Interval pengiriman perintah (sesuaikan sesuai kebutuhan)
                }
            });
        }

        private void belakang_MouseUp(object sender, MouseEventArgs e)
        {
            isButtonHeld = false; // Menghentikan pengiriman perintah
        }

        private void kiri_MouseDown(object sender, MouseEventArgs e)
        {
            isButtonHeld = true;
            Task.Run(() =>
            {
                while (isButtonHeld)
                {
                    SendModeCommand("kiri");
                    Thread.Sleep(100); // Interval pengiriman perintah (sesuaikan sesuai kebutuhan)
                }
            });
        }

        private void kiri_MouseUp(object sender, MouseEventArgs e)
        {
            isButtonHeld = false; // Menghentikan pengiriman perintah
        }

        private void kanan_MouseDown(object sender, MouseEventArgs e)
        {
            isButtonHeld = true;
            Task.Run(() =>
            {
                while (isButtonHeld)
                {
                    SendModeCommand("kanan");
                    Thread.Sleep(100); // Interval pengiriman perintah (sesuaikan sesuai kebutuhan)
                }
            });
        }

        private void kanan_MouseUp(object sender, MouseEventArgs e)
        {
            isButtonHeld = false; // Menghentikan pengiriman perintah
        }

        private void SendModeCommand(string mode)
        {
            try
            {
                if (client1 != null)
                {
                    NetworkStream stream = client1.GetStream();
                    StreamWriter writer = new StreamWriter(stream) { AutoFlush = true };
                    writer.WriteLine(mode);
                }
            }
            catch (Exception ex)
            {
                MessageBox.Show($"Error sending command: {ex.Message}");
            }
        }

        private void train1_Click(object sender, EventArgs e)
        {
            this.Hide();
            baseStationForm.Show();
        }

        private void ip_Click(object sender, EventArgs e)
        {

        }
    }
}
