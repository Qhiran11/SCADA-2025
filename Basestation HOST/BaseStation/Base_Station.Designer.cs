namespace BaseStation
{
    partial class Base_Station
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
            lbBaseStation = new Label();
            ROBOT_1 = new Panel();
            statusR1 = new Label();
            status1 = new Label();
            bgTrainR1 = new PictureBox();
            ROBOT_2 = new Panel();
            statusR2 = new Label();
            status2 = new Label();
            bgTrainR2 = new PictureBox();
            toolbar = new Panel();
            ip = new Label();
            robot1Pic = new PictureBox();
            robot2Pic = new PictureBox();
            pictureBox1 = new PictureBox();
            pictureBox2 = new PictureBox();
            picMode = new PictureBox();
            Mode2 = new PictureBox();
            Mode4 = new PictureBox();
            Mode1 = new PictureBox();
            Mode3 = new PictureBox();
            Mode5 = new PictureBox();
            panelMode = new Panel();
            train2 = new PictureBox();
            train1 = new PictureBox();
            ROBOT_1.SuspendLayout();
            ((System.ComponentModel.ISupportInitialize)bgTrainR1).BeginInit();
            ROBOT_2.SuspendLayout();
            ((System.ComponentModel.ISupportInitialize)bgTrainR2).BeginInit();
            toolbar.SuspendLayout();
            ((System.ComponentModel.ISupportInitialize)robot1Pic).BeginInit();
            ((System.ComponentModel.ISupportInitialize)robot2Pic).BeginInit();
            ((System.ComponentModel.ISupportInitialize)pictureBox1).BeginInit();
            ((System.ComponentModel.ISupportInitialize)pictureBox2).BeginInit();
            ((System.ComponentModel.ISupportInitialize)picMode).BeginInit();
            ((System.ComponentModel.ISupportInitialize)Mode2).BeginInit();
            ((System.ComponentModel.ISupportInitialize)Mode4).BeginInit();
            ((System.ComponentModel.ISupportInitialize)Mode1).BeginInit();
            ((System.ComponentModel.ISupportInitialize)Mode3).BeginInit();
            ((System.ComponentModel.ISupportInitialize)Mode5).BeginInit();
            panelMode.SuspendLayout();
            ((System.ComponentModel.ISupportInitialize)train2).BeginInit();
            ((System.ComponentModel.ISupportInitialize)train1).BeginInit();
            SuspendLayout();
            // 
            // lbBaseStation
            // 
            lbBaseStation.AutoSize = true;
            lbBaseStation.Font = new Font("Cooper Black", 25F, FontStyle.Regular, GraphicsUnit.Point, 0);
            lbBaseStation.Location = new Point(480, 76);
            lbBaseStation.Name = "lbBaseStation";
            lbBaseStation.Size = new Size(427, 57);
            lbBaseStation.TabIndex = 2;
            lbBaseStation.Text = "BASE STATION";
            lbBaseStation.TextAlign = ContentAlignment.MiddleCenter;
            // 
            // ROBOT_1
            // 
            ROBOT_1.BackColor = Color.AliceBlue;
            ROBOT_1.Controls.Add(statusR1);
            ROBOT_1.Controls.Add(status1);
            ROBOT_1.Controls.Add(bgTrainR1);
            ROBOT_1.Location = new Point(110, 54);
            ROBOT_1.Name = "ROBOT_1";
            ROBOT_1.Size = new Size(264, 165);
            ROBOT_1.TabIndex = 2;
            ROBOT_1.Paint += ROBOT_1_Paint;
            // 
            // statusR1
            // 
            statusR1.BackColor = Color.FromArgb(0, 176, 240);
            statusR1.Font = new Font("Copperplate Gothic Bold", 16F);
            statusR1.ForeColor = Color.White;
            statusR1.Location = new Point(37, 83);
            statusR1.Name = "statusR1";
            statusR1.Size = new Size(189, 40);
            statusR1.TabIndex = 1;
            statusR1.Text = "Training";
            statusR1.TextAlign = ContentAlignment.MiddleCenter;
            statusR1.Click += statusR1_Click;
            // 
            // status1
            // 
            status1.BackColor = Color.Transparent;
            status1.Font = new Font("Impact", 22F, FontStyle.Bold);
            status1.ForeColor = Color.Black;
            status1.Location = new Point(37, 12);
            status1.Name = "status1";
            status1.Size = new Size(194, 45);
            status1.TabIndex = 0;
            status1.Text = "ROBOT 1";
            status1.TextAlign = ContentAlignment.MiddleCenter;
            status1.Click += status1_Click;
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
            // ROBOT_2
            // 
            ROBOT_2.BackColor = Color.AliceBlue;
            ROBOT_2.Controls.Add(statusR2);
            ROBOT_2.Controls.Add(status2);
            ROBOT_2.Controls.Add(bgTrainR2);
            ROBOT_2.Location = new Point(1014, 54);
            ROBOT_2.Name = "ROBOT_2";
            ROBOT_2.Size = new Size(264, 165);
            ROBOT_2.TabIndex = 3;
            // 
            // statusR2
            // 
            statusR2.BackColor = Color.FromArgb(0, 176, 240);
            statusR2.Font = new Font("Copperplate Gothic Bold", 16F);
            statusR2.ForeColor = Color.White;
            statusR2.Location = new Point(38, 82);
            statusR2.Name = "statusR2";
            statusR2.Size = new Size(189, 40);
            statusR2.TabIndex = 1;
            statusR2.Text = "Training";
            statusR2.TextAlign = ContentAlignment.MiddleCenter;
            // 
            // status2
            // 
            status2.BackColor = Color.Transparent;
            status2.Font = new Font("Impact", 22F, FontStyle.Bold);
            status2.ForeColor = Color.Black;
            status2.Location = new Point(37, 12);
            status2.Name = "status2";
            status2.Size = new Size(194, 45);
            status2.TabIndex = 0;
            status2.Text = "ROBOT 2";
            status2.TextAlign = ContentAlignment.MiddleCenter;
            // 
            // bgTrainR2
            // 
            bgTrainR2.BackColor = Color.Transparent;
            bgTrainR2.Image = Properties.Resources.Picture1;
            bgTrainR2.Location = new Point(3, 71);
            bgTrainR2.Name = "bgTrainR2";
            bgTrainR2.Size = new Size(257, 63);
            bgTrainR2.SizeMode = PictureBoxSizeMode.StretchImage;
            bgTrainR2.TabIndex = 3;
            bgTrainR2.TabStop = false;
            // 
            // toolbar
            // 
            toolbar.BackColor = Color.AliceBlue;
            toolbar.Controls.Add(ip);
            toolbar.Controls.Add(lbBaseStation);
            toolbar.Location = new Point(0, 0);
            toolbar.Name = "toolbar";
            toolbar.Size = new Size(1387, 241);
            toolbar.TabIndex = 3;
            // 
            // ip
            // 
            ip.AutoSize = true;
            ip.Font = new Font("Cooper Black", 20F, FontStyle.Regular, GraphicsUnit.Point, 0);
            ip.Location = new Point(597, 147);
            ip.Name = "ip";
            ip.Size = new Size(186, 46);
            ip.TabIndex = 3;
            ip.Text = "\"0.0.0.0\"";
            ip.TextAlign = ContentAlignment.MiddleCenter;
            // 
            // robot1Pic
            // 
            robot1Pic.BackColor = Color.Transparent;
            robot1Pic.Image = Properties.Resources.Picture2;
            robot1Pic.Location = new Point(99, 289);
            robot1Pic.Name = "robot1Pic";
            robot1Pic.Size = new Size(284, 409);
            robot1Pic.SizeMode = PictureBoxSizeMode.AutoSize;
            robot1Pic.TabIndex = 5;
            robot1Pic.TabStop = false;
            // 
            // robot2Pic
            // 
            robot2Pic.BackColor = Color.Transparent;
            robot2Pic.Image = Properties.Resources.Picture2;
            robot2Pic.Location = new Point(1007, 289);
            robot2Pic.Name = "robot2Pic";
            robot2Pic.Size = new Size(284, 409);
            robot2Pic.SizeMode = PictureBoxSizeMode.AutoSize;
            robot2Pic.TabIndex = 6;
            robot2Pic.TabStop = false;
            // 
            // pictureBox1
            // 
            pictureBox1.BackColor = Color.White;
            pictureBox1.Location = new Point(546, -3);
            pictureBox1.Name = "pictureBox1";
            pictureBox1.Size = new Size(15, 1000);
            pictureBox1.TabIndex = 7;
            pictureBox1.TabStop = false;
            // 
            // pictureBox2
            // 
            pictureBox2.BackColor = Color.White;
            pictureBox2.Location = new Point(826, -3);
            pictureBox2.Name = "pictureBox2";
            pictureBox2.Size = new Size(15, 1000);
            pictureBox2.TabIndex = 8;
            pictureBox2.TabStop = false;
            // 
            // picMode
            // 
            picMode.BackColor = Color.Transparent;
            picMode.Image = Properties.Resources.mode;
            picMode.Location = new Point(0, 7);
            picMode.Name = "picMode";
            picMode.Size = new Size(253, 81);
            picMode.SizeMode = PictureBoxSizeMode.Zoom;
            picMode.TabIndex = 3;
            picMode.TabStop = false;
            // 
            // Mode2
            // 
            Mode2.BackColor = Color.Transparent;
            Mode2.Image = Properties.Resources.Picture4;
            Mode2.Location = new Point(50, 162);
            Mode2.Name = "Mode2";
            Mode2.Size = new Size(153, 44);
            Mode2.SizeMode = PictureBoxSizeMode.Zoom;
            Mode2.TabIndex = 9;
            Mode2.TabStop = false;
            Mode2.Click += Mode2_Click;
            // 
            // Mode4
            // 
            Mode4.BackColor = Color.Transparent;
            Mode4.Image = Properties.Resources.Picture6;
            Mode4.Location = new Point(50, 300);
            Mode4.Name = "Mode4";
            Mode4.Size = new Size(153, 44);
            Mode4.SizeMode = PictureBoxSizeMode.Zoom;
            Mode4.TabIndex = 10;
            Mode4.TabStop = false;
            Mode4.Click += Mode4_Click;
            // 
            // Mode1
            // 
            Mode1.BackColor = Color.Transparent;
            Mode1.Image = Properties.Resources.Picture3;
            Mode1.Location = new Point(50, 97);
            Mode1.Name = "Mode1";
            Mode1.Size = new Size(153, 44);
            Mode1.SizeMode = PictureBoxSizeMode.Zoom;
            Mode1.TabIndex = 11;
            Mode1.TabStop = false;
            Mode1.Click += Mode1_Click;
            // 
            // Mode3
            // 
            Mode3.BackColor = Color.Transparent;
            Mode3.Image = Properties.Resources.Picture5;
            Mode3.Location = new Point(50, 229);
            Mode3.Name = "Mode3";
            Mode3.Size = new Size(153, 44);
            Mode3.SizeMode = PictureBoxSizeMode.Zoom;
            Mode3.TabIndex = 12;
            Mode3.TabStop = false;
            Mode3.Click += Mode3_Click;
            // 
            // Mode5
            // 
            Mode5.BackColor = Color.Transparent;
            Mode5.Image = Properties.Resources.mode6;
            Mode5.Location = new Point(50, 364);
            Mode5.Name = "Mode5";
            Mode5.Size = new Size(153, 44);
            Mode5.SizeMode = PictureBoxSizeMode.Zoom;
            Mode5.TabIndex = 13;
            Mode5.TabStop = false;
            Mode5.Click += Mode5_Click;
            // 
            // panelMode
            // 
            panelMode.BackColor = Color.Transparent;
            panelMode.Controls.Add(Mode1);
            panelMode.Controls.Add(picMode);
            panelMode.Controls.Add(Mode5);
            panelMode.Controls.Add(Mode2);
            panelMode.Controls.Add(Mode3);
            panelMode.Controls.Add(Mode4);
            panelMode.Location = new Point(567, 247);
            panelMode.Name = "panelMode";
            panelMode.Size = new Size(253, 425);
            panelMode.TabIndex = 14;
            // 
            // train2
            // 
            train2.BackColor = Color.Transparent;
            train2.Image = Properties.Resources.train1;
            train2.Location = new Point(864, 290);
            train2.Name = "train2";
            train2.Size = new Size(79, 79);
            train2.SizeMode = PictureBoxSizeMode.Zoom;
            train2.TabIndex = 14;
            train2.TabStop = false;
            train2.Click += train2_Click;
            // 
            // train1
            // 
            train1.BackColor = Color.Transparent;
            train1.Image = Properties.Resources.train2;
            train1.Location = new Point(444, 290);
            train1.Name = "train1";
            train1.Size = new Size(79, 79);
            train1.SizeMode = PictureBoxSizeMode.Zoom;
            train1.TabIndex = 15;
            train1.TabStop = false;
            train1.Click += train1_Click;
            // 
            // Base_Station
            // 
            AutoScaleDimensions = new SizeF(10F, 25F);
            AutoScaleMode = AutoScaleMode.Font;
            BackColor = Color.Gray;
            BackgroundImage = Properties.Resources.bg2;
            BackgroundImageLayout = ImageLayout.Stretch;
            ClientSize = new Size(1387, 792);
            Controls.Add(train1);
            Controls.Add(train2);
            Controls.Add(panelMode);
            Controls.Add(robot2Pic);
            Controls.Add(robot1Pic);
            Controls.Add(ROBOT_2);
            Controls.Add(ROBOT_1);
            Controls.Add(toolbar);
            Controls.Add(pictureBox2);
            Controls.Add(pictureBox1);
            DoubleBuffered = true;
            FormBorderStyle = FormBorderStyle.FixedSingle;
            MaximizeBox = false;
            Name = "Base_Station";
            Text = "Base Station (SCADA-RT)";
            Load += Base_Station_Load;
            ROBOT_1.ResumeLayout(false);
            ((System.ComponentModel.ISupportInitialize)bgTrainR1).EndInit();
            ROBOT_2.ResumeLayout(false);
            ((System.ComponentModel.ISupportInitialize)bgTrainR2).EndInit();
            toolbar.ResumeLayout(false);
            toolbar.PerformLayout();
            ((System.ComponentModel.ISupportInitialize)robot1Pic).EndInit();
            ((System.ComponentModel.ISupportInitialize)robot2Pic).EndInit();
            ((System.ComponentModel.ISupportInitialize)pictureBox1).EndInit();
            ((System.ComponentModel.ISupportInitialize)pictureBox2).EndInit();
            ((System.ComponentModel.ISupportInitialize)picMode).EndInit();
            ((System.ComponentModel.ISupportInitialize)Mode2).EndInit();
            ((System.ComponentModel.ISupportInitialize)Mode4).EndInit();
            ((System.ComponentModel.ISupportInitialize)Mode1).EndInit();
            ((System.ComponentModel.ISupportInitialize)Mode3).EndInit();
            ((System.ComponentModel.ISupportInitialize)Mode5).EndInit();
            panelMode.ResumeLayout(false);
            ((System.ComponentModel.ISupportInitialize)train2).EndInit();
            ((System.ComponentModel.ISupportInitialize)train1).EndInit();
            ResumeLayout(false);
            PerformLayout();
        }

        #endregion
        private Label lbBaseStation;
        private Panel ROBOT_1;
        private Label statusR1;
        private Label status1;
        private Panel ROBOT_2;
        private Label statusR2;
        private Label status2;
        private Panel toolbar;
        private PictureBox robot1Pic;
        private PictureBox robot2Pic;
        private PictureBox pictureBox1;
        private PictureBox pictureBox2;
        private PictureBox bgTrainR1;
        private PictureBox bgTrainR2;
        private PictureBox picMode;
        private PictureBox Mode2;
        private PictureBox Mode4;
        private PictureBox Mode1;
        private PictureBox Mode3;
        private PictureBox Mode5;
        private Panel panelMode;
        private PictureBox train2;
        private PictureBox train1;
        private Label ip;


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

        private void status_koneksi()
        {
            //int centersts2 = (KoneksiR1.Width - label2.Width) / 2;
            //int centersts3 = (KoneksiR2.Width - label3.Width) / 2;
            //label2.Location = new Point(centersts2, 70);
            //label3.Location = new Point(centersts3, 70);
            
        }

        private void ModeRobot()
        {
            int centersts2 = (ROBOT_1.Width - statusR1.Width) / 2;
            int centersts3 = (ROBOT_2.Width - statusR2.Width) / 2;
            statusR1.Location = new Point(centersts2, 83);
            statusR2.Location = new Point(centersts3, 83);

            int centersts4 = (ROBOT_1.Width - bgTrainR1.Width) / 2;
            int centersts5 = (ROBOT_2.Width - bgTrainR2.Width) / 2;
            bgTrainR1.Location = new Point(centersts4, bgTrainR1.Location.Y);
            bgTrainR2.Location = new Point(centersts5, bgTrainR2.Location.Y);
        }
    }
}
