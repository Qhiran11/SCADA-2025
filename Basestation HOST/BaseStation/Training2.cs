using System;
using System;
using System.Collections.Generic;
using System.IO;
using System.Net.Sockets;
using System.Threading;
using System.Windows.Forms;

namespace BaseStation
{
    public partial class Training2 : Form
    {
        private TcpClient client1;
        private TcpClient client2;
        private List<TcpClient> connectedClients;
        private Base_Station baseStationForm;

        public Training2(List<TcpClient> clients, Base_Station baseStationForm)
        {
            InitializeComponent();
            this.connectedClients = clients;

            // Assign client1 and client2 if available
            if (connectedClients.Count > 0)
                client1 = connectedClients[0];
            if (connectedClients.Count > 1)
                client2 = connectedClients[1];
            this.baseStationForm = baseStationForm;
        }

        private void Training2_Load(object sender, EventArgs e)
        {
            CenterLabel5();
            kanan.Image = RotateImage1(kanan.Image);
            kiri.Image = RotateImage2(kiri.Image);
            belakang.Image = RotateImage3(belakang.Image);





            // Panggil fungsi untuk setiap objek
            InitializeObject(panel1, pictureField);
            InitializeObject(robot2Pic, pictureField);
            InitializeObject(ROBOT_2, pictureField);
            InitializeObject(train2, pictureField);

            InitializeObject(segitiga, pictureField);
            InitializeObject(kotak, pictureField);
            InitializeObject(X, pictureField);
            InitializeObject(bulat, pictureField);
        }

        private void depan_Click(object sender, EventArgs e)
        {
            SendModeCommand("maju");
        }

        private void belakang_Click(object sender, EventArgs e)
        {
            SendModeCommand("mundur");
        }

        private void kiri_Click(object sender, EventArgs e)
        {
            SendModeCommand("kiri");
        }

        private void kanan_Click(object sender, EventArgs e)
        {
            SendModeCommand("kanan");
        }

        private void SendModeCommand(string mode)
        {
            try
            {
                if (client2 != null)
                {
                    NetworkStream stream = client2.GetStream();
                    StreamWriter writer = new StreamWriter(stream) { AutoFlush = true };
                    writer.WriteLine(mode);
                }
            }
            catch (Exception ex)
            {
                MessageBox.Show($"Error sending command: {ex.Message}");
            }
        }

        private void train2_Click(object sender, EventArgs e)
        {
            this.Hide();
            baseStationForm.Show();
        }

        
    }
}
