using System;
using System.IO.Ports; // Untuk Serial Port
using System.Net.Sockets; // Untuk Telnet
using System.Drawing;
using System.Drawing.Drawing2D;
using System.Windows.Forms;
using static System.Windows.Forms.VisualStyles.VisualStyleElement;
using System.Net;
using System.Text;
using System.Net.Http;
using System.Net.NetworkInformation;
using System.Threading;
using design;
using System.Timers;
using static System.Windows.Forms.VisualStyles.VisualStyleElement.StartPanel;

namespace BaseStation
{
    public partial class Base_Station : Form
    {
        private TcpClient telnetClient;
        private StreamWriter telnetWriter;
        private StreamReader telnetReader;

        private TcpListener tcpListener;
        private Thread listenerThread;
        private Thread wifiMonitorThread;
        public TcpClient connectedClient;
        private System.Windows.Forms.Timer modeTimer;
        transparantItem1 TI = new transparantItem1();


        public Base_Station()
        {
            InitializeComponent();


            //InitializeObject(robot1Pic, pictureField);
            //InitializeObject(robot2Pic, pictureField);
            //InitializeObject(ROBOT_1, pictureField);
            //InitializeObject(ROBOT_2, pictureField);
            //InitializeObject(panelMode, pictureField);
            //InitializeObject(train1, pictureField);
            //InitializeObject(train2, pictureField);




            connection();

            wifiMonitorThread = new Thread(MonitorWifiConnection);
            wifiMonitorThread.Start();

        }


        private void Base_Station_Load(object sender, EventArgs e)
        {

        }

        private void connection()
        {
            try
            {
                // Tentukan alamat IP dan port yang akan digunakan oleh server
                string ipAddress = "0.0.0.0";  // Menggunakan semua alamat IP yang tersedia
                int port = 28097;  // Ganti dengan port yang sesuai

                tcpListener = new TcpListener(IPAddress.Parse(ipAddress), port);
                tcpListener.Start(); // Memulai mendengarkan koneksi

                // Jalankan thread untuk mendengarkan koneksi
                listenerThread = new Thread(new ThreadStart(ListenForClients));
                listenerThread.Start();


                //string allowedIp1 = "192.168.43.41"; // IP klien pertama yang diperbolehkan
                //string allowedIp2 = "192.168.43.42"; // IP klien kedua yang diperbolehkan
                //int port = 28097; // Port untuk server

                //tcpListener = new TcpListener(IPAddress.Any, port);
                //tcpListener.Start(); // Memulai mendengarkan koneksi

                //// Jalankan thread untuk mendengarkan koneksi
                //listenerThread = new Thread(() => ListenForClients(allowedIp1, allowedIp2));
                //listenerThread.Start();

                MonitorConnections();

            }
            catch (Exception ex)
            {
                MessageBox.Show("Terjadi kesalahan saat memulai server: " + ex.Message);
            }
        }




        private int maxConnections = 2;
        private TcpClient client1;
        private TcpClient client2;
        private List<TcpClient> connectedClients = new List<TcpClient>();

        private void ListenForClients()
        {
            try
            {
                while (true)
                {
                    // Terima koneksi baru
                    TcpClient newClient = tcpListener.AcceptTcpClient();

                    lock (this)
                    {
                        // Periksa apakah jumlah koneksi sudah mencapai batas maksimal
                        if (connectedClients.Count >= maxConnections)
                        {
                            // Tolak koneksi baru
                            newClient.Close();
                            continue;
                        }

                        if (client1 == null)
                        {
                            client1 = newClient;
                            connectedClients.Add(client1);
                            Invoke((MethodInvoker)delegate
                            {
                                MessageBox.Show("Perangkat terhubung.");
                                //label2.Text = "Connected";
                                //status_koneksi();
                            });
                        }
                        else if (client2 == null)
                        {
                            client2 = newClient;
                            connectedClients.Add(client2);
                            Invoke((MethodInvoker)delegate
                            {
                                MessageBox.Show("Perangkat terhubung.");
                                //label3.Text = "Connected";
                                //status_koneksi();
                            });
                        }





                    }
                }
            }
            catch (Exception ex)
            {
                MessageBox.Show("Kesalahan saat menerima koneksi: " + ex.Message);
            }
        }


        //private void ListenForClients(string allowedIp1, string allowedIp2)
        //{
        //    while (true)
        //    {
        //        try
        //        {
        //            // Menerima koneksi dari klien
        //            TcpClient client = tcpListener.AcceptTcpClient();
        //            string clientIp = ((System.Net.IPEndPoint)client.Client.RemoteEndPoint).Address.ToString();

        //            // Periksa apakah IP klien diizinkan
        //            if (clientIp == allowedIp1 || clientIp == allowedIp2)
        //            {
        //                if (clientIp == allowedIp1)
        //                {
        //                    Invoke((MethodInvoker)delegate
        //                    {
        //                        MessageBox.Show("Perangkat terhubung.");
        //                        label2.Text = "Connected";
        //                    });
        //                }
        //                else if (clientIp == allowedIp2)
        //                {
        //                    Invoke((MethodInvoker)delegate
        //                    {
        //                        MessageBox.Show("Perangkat terhubung.");
        //                        label3.Text = "Connected";
        //                    });
        //                }
        //                // Proses koneksi dari klien
        //                MessageBox.Show($"Koneksi diterima dari {clientIp}");
        //                status_koneksi();
        //                HandleClient(client);
        //            }
        //            else
        //            {
        //                // Tutup koneksi jika IP tidak diizinkan
        //                MessageBox.Show($"Koneksi dari IP {clientIp} ditolak.");
        //                client.Close();
        //            }
        //        }
        //        catch (Exception ex)
        //        {
        //            MessageBox.Show("Kesalahan saat menerima koneksi: " + ex.Message);
        //        }
        //    }
        //}

        //private void HandleClient(TcpClient client)
        //{
        //    // Proses komunikasi dengan klien di sini
        //    NetworkStream stream = client.GetStream();
        //    byte[] buffer = Encoding.ASCII.GetBytes("Selamat datang, klien!");
        //    stream.Write(buffer, 0, buffer.Length);
        //    stream.Close();
        //    client.Close();
        //}



        private void DisconnectClient(TcpClient client)
        {
            lock (this)
            {
                if (client == client1)
                {
                    client1 = null;
                    if (connectedClients.Contains(client))
                    {
                        connectedClients.Remove(client);
                        client.Close();

                    }

                    Invoke((MethodInvoker)delegate
                    {
                        statusR1.Text = "Not Connected";
                        //status_koneksi();
                    });
                }


                else if (client == client2)
                {
                    client2 = null;
                    if (connectedClients.Contains(client))
                    {
                        connectedClients.Remove(client);
                        client.Close();

                    }

                    Invoke((MethodInvoker)delegate
                    {

                        statusR2.Text = "Not Connected";
                        //status_koneksi();
                    });

                }


                if (client1 == null && client2 == null)
                {

                    Invoke((MethodInvoker)delegate
                    {
                        statusR1.Text = statusR2.Text = "Not Connected";

                        //status_koneksi();
                    });
                }
            }
        }


        private void MonitorConnections()
        {
            Task.Run(() =>
            {
                while (true)
                {
                    lock (this)
                    {
                        if (client1 != null && !IsClientConnected(client1))
                        {
                            DisconnectClient(client1);

                        }

                        // Periksa koneksi client2
                        if (client2 != null && !IsClientConnected(client2))
                        {
                            DisconnectClient(client2);

                        }
                    }
                    Thread.Sleep(1000); // Periksa setiap 1 detik
                }
            });
        }

        private bool IsClientConnected(TcpClient client)
        {
            try
            {
                return !(client.Client.Poll(1, SelectMode.SelectRead) && client.Available == 0);
            }
            catch
            {
                return false;
            }
        }


        private void SendModeCommand(string mode)
        {
            try
            {
                lock (this)
                {
                    if (connectedClients.Count > 0)
                    {
                        foreach (var client in connectedClients)
                        {
                            NetworkStream networkStream = client.GetStream();
                            StreamWriter writer = new StreamWriter(networkStream) { AutoFlush = true };
                            writer.WriteLine($"Mode {mode}");
                        }
                        UpdateModeStatus(mode);
                    }

                }
            }
            catch (Exception ex)
            {
                MessageBox.Show("Terjadi kesalahan saat mengirim data: " + ex.Message);
            }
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
                        ip.Location = new Point((toolbar.Width - ip.Width) / 2, toolbar.Height - ip.Height - 10);
                    });
                }
                else
                {
                    Invoke((MethodInvoker)delegate
                    {
                        ip.Text = "\"0.0.0.0\"";
                        ip.Location = new Point((toolbar.Width - ip.Width) / 2, toolbar.Height - ip.Height - 10);
                    });
                }

                Thread.Sleep(3000);
            }
        }



        private void UpdateModeStatus(string mode)
        {
            statusR1.Text = statusR2.Text = $"Mode {mode}";
        }

        // Event handler untuk tombol Mode
        private void Mode1_Click(object sender, EventArgs e)
        {
            SendModeCommand("1");
            Mode1.Image = Properties.Resources.Picture33;
            ModeRobot();
            StartModeTimer();

        }
        private void Mode2_Click(object sender, EventArgs e)
        {
            SendModeCommand("2");
            Mode2.Image = Properties.Resources.Picture44;
            ModeRobot();
            StartModeTimer();
        }
        private void Mode3_Click(object sender, EventArgs e)
        {
            SendModeCommand("3");
            Mode3.Image = Properties.Resources.Picture55;
            ModeRobot();
            StartModeTimer();
        }
        private void Mode4_Click(object sender, EventArgs e)
        {
            SendModeCommand("4");
            Mode4.Image = Properties.Resources.Picture66;
            ModeRobot();
            StartModeTimer();
        }
        private void Mode5_Click(object sender, EventArgs e)
        {
            SendModeCommand("5");
            Mode5.Image = Properties.Resources.mode66;
            ModeRobot();
            StartModeTimer();
        }


        private void train1_Click(object sender, EventArgs e)
        {
            if (client1 == null)
            {
                MessageBox.Show("Client 1 tidak terhubung");
            }
            else
            {
                this.Hide();
                Training1 trainingForm = new Training1(connectedClients, this);
                trainingForm.Show();
            }
        }


        private void train2_Click(object sender, EventArgs e)
        {
            if (client2 == null)
            {
                MessageBox.Show("Client 2 tidak terhubung");
            }

            else
            {
                this.Hide();
                Training2 trainingForm = new Training2(connectedClients, this);
                trainingForm.Show();
            }
        }





        private void statusR1_Click(object sender, EventArgs e)
        {

        }

        private void label3_Click(object sender, EventArgs e)
        {

        }
        private void StartModeTimer()
        {
            if (modeTimer == null)
            {
                modeTimer = new System.Windows.Forms.Timer();
                modeTimer.Interval = 200; // 500 ms
                modeTimer.Tick += ModeTimer_Tick;
            }

            modeTimer.Start();
        }

        private void ModeTimer_Tick(object sender, EventArgs e)
        {
            modeTimer.Stop(); // Hentikan timer
            Mode1.Image = Properties.Resources.Picture3;
            Mode2.Image = Properties.Resources.Picture4;
            Mode3.Image = Properties.Resources.Picture5;
            Mode4.Image = Properties.Resources.Picture6;
            Mode5.Image = Properties.Resources.mode6;
        }

        private void status1_Click(object sender, EventArgs e)
        {

        }

        private void ROBOT_1_Paint(object sender, PaintEventArgs e)
        {

        }

        private void KoneksiR1_Paint(object sender, PaintEventArgs e)
        {

        }

        private void pictureField_Click(object sender, EventArgs e)
        {

        }
    }
}
