using static System.Windows.Forms.VisualStyles.VisualStyleElement;
using System.Security.Cryptography;

namespace BaseStation
{
    partial class Training1
    {
        /// <summary>
        ///  Required designer variable.
        /// </summary>
        private System.ComponentModel.IContainer components = null;

        /// <summary>
        ///  Clean up any resources being used.
        /// </summary>
        /// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
        protected override void Dispose(bool disposing)
        {
            if (disposing && (components != null))
            {
                components.Dispose();
            }
            base.Dispose(disposing);
        }

        #region Windows Form Designer generated code

        /// <summary>
        ///  Required method for Designer support - do not modify
        ///  the contents of this method with the code editor.
        /// </summary>
        private void InitializeComponent()
        {
            ROBOT_1 = new Panel();
            statusR1 = new Label();
            status1 = new Label();
            bgTrainR1 = new PictureBox();
            robot1Pic = new PictureBox();
            pictureField = new PictureBox();
            train1 = new PictureBox();
            depan = new PictureBox();
            kanan = new PictureBox();
            kiri = new PictureBox();
            belakang = new PictureBox();
            panel1 = new Panel();
            bulat = new PictureBox();
            segitiga = new PictureBox();
            kotak = new PictureBox();
            X = new PictureBox();
            toolbar = new Panel();
            ip = new Label();
            KoneksiR1 = new Panel();
            label1 = new Label();
            label2 = new Label();
            BgLabel1 = new PictureBox();
            KoneksiR2 = new Panel();
            label4 = new Label();
            label3 = new Label();
            BgLabel4 = new PictureBox();
            lbBaseStation = new Label();
            ROBOT_1.SuspendLayout();
            ((System.ComponentModel.ISupportInitialize)bgTrainR1).BeginInit();
            ((System.ComponentModel.ISupportInitialize)robot1Pic).BeginInit();
            ((System.ComponentModel.ISupportInitialize)pictureField).BeginInit();
            ((System.ComponentModel.ISupportInitialize)train1).BeginInit();
            ((System.ComponentModel.ISupportInitialize)depan).BeginInit();
            ((System.ComponentModel.ISupportInitialize)kanan).BeginInit();
            ((System.ComponentModel.ISupportInitialize)kiri).BeginInit();
            ((System.ComponentModel.ISupportInitialize)belakang).BeginInit();
            panel1.SuspendLayout();
            ((System.ComponentModel.ISupportInitialize)bulat).BeginInit();
            ((System.ComponentModel.ISupportInitialize)segitiga).BeginInit();
            ((System.ComponentModel.ISupportInitialize)kotak).BeginInit();
            ((System.ComponentModel.ISupportInitialize)X).BeginInit();
            toolbar.SuspendLayout();
            KoneksiR1.SuspendLayout();
            ((System.ComponentModel.ISupportInitialize)BgLabel1).BeginInit();
            KoneksiR2.SuspendLayout();
            ((System.ComponentModel.ISupportInitialize)BgLabel4).BeginInit();
            SuspendLayout();
            // 
            // ROBOT_1
            // 
            ROBOT_1.Controls.Add(statusR1);
            ROBOT_1.Controls.Add(status1);
            ROBOT_1.Controls.Add(bgTrainR1);
            ROBOT_1.Location = new Point(54, 223);
            ROBOT_1.Name = "ROBOT_1";
            ROBOT_1.Size = new Size(263, 165);
            ROBOT_1.TabIndex = 2;
            // 
            // statusR1
            // 
            statusR1.BackColor = Color.FromArgb(0, 176, 240);
            statusR1.Font = new Font("Copperplate Gothic Bold", 16F);
            statusR1.ForeColor = Color.White;
            statusR1.Location = new Point(25, 83);
            statusR1.Name = "statusR1";
            statusR1.Size = new Size(189, 40);
            statusR1.TabIndex = 1;
            statusR1.Text = "Training";
            statusR1.TextAlign = ContentAlignment.MiddleCenter;
            // 
            // status1
            // 
            status1.BackColor = Color.Transparent;
            status1.Font = new Font("Impact", 22F, FontStyle.Bold);
            status1.ForeColor = Color.White;
            status1.Location = new Point(22, 12);
            status1.Name = "status1";
            status1.Size = new Size(194, 45);
            status1.TabIndex = 0;
            status1.Text = "ROBOT 1";
            status1.TextAlign = ContentAlignment.MiddleCenter;
            // 
            // bgTrainR1
            // 
            bgTrainR1.BackColor = Color.Transparent;
            bgTrainR1.Image = Properties.Resources.Picture1;
            bgTrainR1.Location = new Point(3, 71);
            bgTrainR1.Name = "bgTrainR1";
            bgTrainR1.Size = new Size(257, 63);
            bgTrainR1.SizeMode = PictureBoxSizeMode.StretchImage;
            bgTrainR1.TabIndex = 2;
            bgTrainR1.TabStop = false;
            // 
            // robot1Pic
            // 
            robot1Pic.BackColor = Color.Transparent;
            robot1Pic.Image = Properties.Resources.Picture2;
            robot1Pic.Location = new Point(348, 192);
            robot1Pic.Name = "robot1Pic";
            robot1Pic.Size = new Size(435, 557);
            robot1Pic.SizeMode = PictureBoxSizeMode.Zoom;
            robot1Pic.TabIndex = 5;
            robot1Pic.TabStop = false;
            // 
            // pictureField
            // 
            pictureField.Image = Properties.Resources.Picture7;
            pictureField.Location = new Point(-221, -190);
            pictureField.Name = "pictureField";
            pictureField.Size = new Size(1809, 1119);
            pictureField.SizeMode = PictureBoxSizeMode.Zoom;
            pictureField.TabIndex = 4;
            pictureField.TabStop = false;
            // 
            // train1
            // 
            train1.BackColor = Color.Transparent;
            train1.Image = Properties.Resources.train1;
            train1.Location = new Point(131, 408);
            train1.Name = "train1";
            train1.Size = new Size(79, 79);
            train1.SizeMode = PictureBoxSizeMode.Zoom;
            train1.TabIndex = 15;
            train1.TabStop = false;
            train1.Click += train1_Click;
            // 
            // depan
            // 
            depan.BackColor = Color.Transparent;
            depan.Image = Properties.Resources.JoyStick;
            depan.Location = new Point(74, 8);
            depan.Name = "depan";
            depan.Size = new Size(62, 75);
            depan.SizeMode = PictureBoxSizeMode.Zoom;
            depan.TabIndex = 17;
            depan.TabStop = false;
            depan.MouseDown += depan_MouseDown;
            depan.MouseUp += depan_MouseUp;
            // 
            // kanan
            // 
            kanan.BackColor = Color.Transparent;
            kanan.Image = Properties.Resources.JoyStick;
            kanan.Location = new Point(126, 58);
            kanan.Name = "kanan";
            kanan.Size = new Size(72, 85);
            kanan.SizeMode = PictureBoxSizeMode.Zoom;
            kanan.TabIndex = 18;
            kanan.TabStop = false;
            kanan.MouseDown += kanan_MouseDown;
            kanan.MouseUp += kanan_MouseUp;
            // 
            // kiri
            // 
            kiri.BackColor = Color.Transparent;
            kiri.Image = Properties.Resources.JoyStick;
            kiri.Location = new Point(14, 58);
            kiri.Name = "kiri";
            kiri.Size = new Size(72, 85);
            kiri.SizeMode = PictureBoxSizeMode.Zoom;
            kiri.TabIndex = 19;
            kiri.TabStop = false;
            kiri.MouseDown += kiri_MouseDown;
            kiri.MouseUp += kiri_MouseUp;
            // 
            // belakang
            // 
            belakang.BackColor = Color.Transparent;
            belakang.Image = Properties.Resources.JoyStick;
            belakang.Location = new Point(74, 115);
            belakang.Name = "belakang";
            belakang.Size = new Size(62, 75);
            belakang.SizeMode = PictureBoxSizeMode.Zoom;
            belakang.TabIndex = 20;
            belakang.TabStop = false;
            belakang.MouseDown += belakang_MouseDown;
            belakang.MouseUp += belakang_MouseUp;
            // 
            // panel1
            // 
            panel1.Controls.Add(belakang);
            panel1.Controls.Add(depan);
            panel1.Controls.Add(kiri);
            panel1.Controls.Add(kanan);
            panel1.Location = new Point(821, 223);
            panel1.Name = "panel1";
            panel1.Size = new Size(216, 232);
            panel1.TabIndex = 21;
            // 
            // bulat
            // 
            bulat.BackColor = Color.Transparent;
            bulat.Image = Properties.Resources.bulat;
            bulat.Location = new Point(835, 499);
            bulat.Name = "bulat";
            bulat.Size = new Size(62, 62);
            bulat.SizeMode = PictureBoxSizeMode.Zoom;
            bulat.TabIndex = 21;
            bulat.TabStop = false;
            // 
            // segitiga
            // 
            segitiga.BackColor = Color.Transparent;
            segitiga.Image = Properties.Resources.segitiga;
            segitiga.Location = new Point(835, 600);
            segitiga.Name = "segitiga";
            segitiga.Size = new Size(62, 62);
            segitiga.SizeMode = PictureBoxSizeMode.Zoom;
            segitiga.TabIndex = 22;
            segitiga.TabStop = false;
            // 
            // kotak
            // 
            kotak.BackColor = Color.Transparent;
            kotak.Image = Properties.Resources.kotak;
            kotak.Location = new Point(1089, 600);
            kotak.Name = "kotak";
            kotak.Size = new Size(62, 62);
            kotak.SizeMode = PictureBoxSizeMode.Zoom;
            kotak.TabIndex = 24;
            kotak.TabStop = false;
            // 
            // X
            // 
            X.BackColor = Color.Transparent;
            X.Image = Properties.Resources.X;
            X.Location = new Point(1089, 499);
            X.Name = "X";
            X.Size = new Size(62, 62);
            X.SizeMode = PictureBoxSizeMode.Zoom;
            X.TabIndex = 23;
            X.TabStop = false;
            // 
            // toolbar
            // 
            toolbar.BackColor = Color.DarkSeaGreen;
            toolbar.Controls.Add(ip);
            toolbar.Controls.Add(KoneksiR1);
            toolbar.Controls.Add(KoneksiR2);
            toolbar.Controls.Add(lbBaseStation);
            toolbar.Location = new Point(0, 0);
            toolbar.Name = "toolbar";
            toolbar.Size = new Size(1387, 153);
            toolbar.TabIndex = 25;
            // 
            // ip
            // 
            ip.AutoSize = true;
            ip.Font = new Font("Cooper Black", 20F, FontStyle.Regular, GraphicsUnit.Point, 0);
            ip.Location = new Point(597, 101);
            ip.Name = "ip";
            ip.Size = new Size(186, 46);
            ip.TabIndex = 3;
            ip.Text = "\"0.0.0.0\"";
            ip.TextAlign = ContentAlignment.MiddleCenter;
            ip.Click += ip_Click;
            // 
            // KoneksiR1
            // 
            KoneksiR1.BackColor = Color.Transparent;
            KoneksiR1.Controls.Add(label1);
            KoneksiR1.Controls.Add(label2);
            KoneksiR1.Controls.Add(BgLabel1);
            KoneksiR1.Location = new Point(54, 14);
            KoneksiR1.Name = "KoneksiR1";
            KoneksiR1.Size = new Size(300, 133);
            KoneksiR1.TabIndex = 1;
            // 
            // label1
            // 
            label1.AutoSize = true;
            label1.BackColor = Color.FromArgb(0, 176, 240);
            label1.Font = new Font("Copperplate Gothic Bold", 16F);
            label1.ForeColor = Color.White;
            label1.Location = new Point(51, 15);
            label1.Name = "label1";
            label1.Size = new Size(195, 35);
            label1.TabIndex = 3;
            label1.Text = "Status R1";
            label1.TextAlign = ContentAlignment.MiddleCenter;
            // 
            // label2
            // 
            label2.AutoSize = true;
            label2.BackColor = Color.Transparent;
            label2.Font = new Font("Berlin Sans FB Demi", 16F, FontStyle.Bold);
            label2.Location = new Point(87, 81);
            label2.Name = "label2";
            label2.Size = new Size(107, 37);
            label2.TabIndex = 1;
            label2.Text = "label2";
            label2.TextAlign = ContentAlignment.MiddleCenter;
            // 
            // BgLabel1
            // 
            BgLabel1.BackColor = Color.Transparent;
            BgLabel1.Image = Properties.Resources.Picture1;
            BgLabel1.Location = new Point(20, 3);
            BgLabel1.Name = "BgLabel1";
            BgLabel1.Size = new Size(257, 63);
            BgLabel1.SizeMode = PictureBoxSizeMode.StretchImage;
            BgLabel1.TabIndex = 4;
            BgLabel1.TabStop = false;
            // 
            // KoneksiR2
            // 
            KoneksiR2.Controls.Add(label4);
            KoneksiR2.Controls.Add(label3);
            KoneksiR2.Controls.Add(BgLabel4);
            KoneksiR2.Location = new Point(1047, 14);
            KoneksiR2.Name = "KoneksiR2";
            KoneksiR2.Size = new Size(300, 122);
            KoneksiR2.TabIndex = 2;
            // 
            // label4
            // 
            label4.AutoSize = true;
            label4.BackColor = Color.FromArgb(0, 176, 240);
            label4.Font = new Font("Copperplate Gothic Bold", 16F);
            label4.ForeColor = Color.White;
            label4.Location = new Point(51, 15);
            label4.Name = "label4";
            label4.Size = new Size(195, 35);
            label4.TabIndex = 3;
            label4.Text = "Status R1";
            label4.TextAlign = ContentAlignment.MiddleCenter;
            // 
            // label3
            // 
            label3.AutoSize = true;
            label3.Font = new Font("Berlin Sans FB Demi", 16F, FontStyle.Bold);
            label3.Location = new Point(87, 81);
            label3.Name = "label3";
            label3.Size = new Size(106, 37);
            label3.TabIndex = 1;
            label3.Text = "label3";
            label3.TextAlign = ContentAlignment.MiddleCenter;
            // 
            // BgLabel4
            // 
            BgLabel4.BackColor = Color.Transparent;
            BgLabel4.Image = Properties.Resources.Picture1;
            BgLabel4.Location = new Point(23, 0);
            BgLabel4.Name = "BgLabel4";
            BgLabel4.Size = new Size(257, 63);
            BgLabel4.SizeMode = PictureBoxSizeMode.StretchImage;
            BgLabel4.TabIndex = 5;
            BgLabel4.TabStop = false;
            // 
            // lbBaseStation
            // 
            lbBaseStation.AutoSize = true;
            lbBaseStation.Font = new Font("Cooper Black", 25F, FontStyle.Regular, GraphicsUnit.Point, 0);
            lbBaseStation.Location = new Point(499, 51);
            lbBaseStation.Name = "lbBaseStation";
            lbBaseStation.Size = new Size(427, 57);
            lbBaseStation.TabIndex = 2;
            lbBaseStation.Text = "BASE STATION";
            lbBaseStation.TextAlign = ContentAlignment.MiddleCenter;
            // 
            // Training1
            // 
            AutoScaleDimensions = new SizeF(10F, 25F);
            AutoScaleMode = AutoScaleMode.Font;
            BackColor = Color.DimGray;
            ClientSize = new Size(1387, 792);
            Controls.Add(kotak);
            Controls.Add(X);
            Controls.Add(segitiga);
            Controls.Add(bulat);
            Controls.Add(panel1);
            Controls.Add(train1);
            Controls.Add(robot1Pic);
            Controls.Add(ROBOT_1);
            Controls.Add(toolbar);
            Controls.Add(pictureField);
            Name = "Training1";
            Text = "Base Station (SCADA-RT)";
            Load += Training1_Load;
            ROBOT_1.ResumeLayout(false);
            ((System.ComponentModel.ISupportInitialize)bgTrainR1).EndInit();
            ((System.ComponentModel.ISupportInitialize)robot1Pic).EndInit();
            ((System.ComponentModel.ISupportInitialize)pictureField).EndInit();
            ((System.ComponentModel.ISupportInitialize)train1).EndInit();
            ((System.ComponentModel.ISupportInitialize)depan).EndInit();
            ((System.ComponentModel.ISupportInitialize)kanan).EndInit();
            ((System.ComponentModel.ISupportInitialize)kiri).EndInit();
            ((System.ComponentModel.ISupportInitialize)belakang).EndInit();
            panel1.ResumeLayout(false);
            ((System.ComponentModel.ISupportInitialize)bulat).EndInit();
            ((System.ComponentModel.ISupportInitialize)segitiga).EndInit();
            ((System.ComponentModel.ISupportInitialize)kotak).EndInit();
            ((System.ComponentModel.ISupportInitialize)X).EndInit();
            toolbar.ResumeLayout(false);
            toolbar.PerformLayout();
            KoneksiR1.ResumeLayout(false);
            KoneksiR1.PerformLayout();
            ((System.ComponentModel.ISupportInitialize)BgLabel1).EndInit();
            KoneksiR2.ResumeLayout(false);
            KoneksiR2.PerformLayout();
            ((System.ComponentModel.ISupportInitialize)BgLabel4).EndInit();
            ResumeLayout(false);
        }

        #endregion
        private Panel KoneksiR22;
        
        private Label label4;
        private Panel ROBOT_1;
        private Label statusR1;
        private Label status1;
        private PictureBox robot1Pic;
        private PictureBox pictureField;
        private PictureBox bgTrainR1;
        private PictureBox train1;
        private PictureBox depan;
        private PictureBox kanan;
        private PictureBox kiri;
        private PictureBox belakang;
        private Panel panel1;
        private PictureBox bulat;
        private PictureBox segitiga;
        private PictureBox kotak;
        private PictureBox X;
        private Panel KoneksiR11;
        private PictureBox BgLabel1;
        private Panel toolbar;
        private Label ip;
        private Panel KoneksiR1;
        private Label label1;
        private Label label2;
        private Panel KoneksiR2;
        private Label label3;
        private Label lbBaseStation;
        private PictureBox BgLabel4;



        //kanan.Image = RotateImage1(kanan.Image);
        //kiri.Image = RotateImage2(kiri.Image);
        //belakang.Image = RotateImage3(belakang.Image);

        private Image RotateImage1(Image img)
        {
            Bitmap rotatedBmp = new Bitmap(img);
            rotatedBmp.RotateFlip(RotateFlipType.Rotate90FlipNone); // Rotasi 90 derajat
            return rotatedBmp;
        }

        private Image RotateImage2(Image img)
        {
            Bitmap rotatedBmp = new Bitmap(img);
            rotatedBmp.RotateFlip(RotateFlipType.Rotate270FlipNone); // Rotasi 90 derajat
            return rotatedBmp;
        }

        private Image RotateImage3(Image img)
        {
            Bitmap rotatedBmp = new Bitmap(img);
            rotatedBmp.RotateFlip(RotateFlipType.Rotate180FlipNone); // Rotasi 90 derajat
            return rotatedBmp;
        }

        void InitializeObject(Control obj, Control parentField)
        {
            var position = this.PointToScreen(obj.Location);
            position = parentField.PointToClient(position);
            obj.Parent = parentField;
            obj.Location = position;
            obj.BackColor = Color.FromArgb(0, 0, 0, 0);

            //var posi = this.PointToScreen(panel1.Location);
            //posi = pictureField.PointToClient(posi);
            //panel1.Parent = pictureField;
            //panel1.Location = posi;

            //panel1.BackColor = Color.FromArgb(0, 0, 0, 0);
        }

        private void CenterLabel5()
        {
            // Fungsi untuk menghitung posisi tengah
            int CenterX(Control parent, Control child) => (parent.Width - child.Width) / 2;

            // Set posisi dan ukuran
            lbBaseStation.Location = new Point(CenterX(toolbar, lbBaseStation), 30);
            KoneksiR2.Size = KoneksiR1.Size;
            label4.Size = label1.Size;

            
            
            label1.Location = new Point(CenterX(KoneksiR1, label1), 10);
            label4.Location = new Point(CenterX(KoneksiR2, label4), 10);
            BgLabel1.Location = new Point(BgLabel1.Location.X, 0);
            BgLabel4.Location = new Point(BgLabel4.Location.X, 0);



            KoneksiR1.Location = new Point(0, 35);
            KoneksiR2.Location = new Point(toolbar.Width - KoneksiR2.Width, 35);

            toolbar.Width = ClientSize.Width;
            toolbar.Location = new Point(0, 0);

            status_koneksi();
        }
        private void status_koneksi()
        {
            int centersts2 = (KoneksiR1.Width - label2.Width) / 2;
            int centersts3 = (KoneksiR2.Width - label3.Width) / 2;
            label2.Location = new Point(centersts2, 70);
            label3.Location = new Point(centersts3, 70);

            ip.Location = new Point((toolbar.Width - ip.Width) / 2, toolbar.Height - ip.Height - 10);
        }

        
    }
}
