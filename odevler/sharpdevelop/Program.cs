using System;
using System.IO.Ports;
using System.Windows.Forms;

namespace TivaArayuz
{
    class AnaForm : Form
    {
        ComboBox portlar = new ComboBox();
        Button baglan = new Button(), saat = new Button(), gonder = new Button();
        TextBox metin = new TextBox(), gelen = new TextBox();
        SerialPort port = new SerialPort();

        AnaForm()
        {
            Text = "Tiva UART";
            ClientSize = new System.Drawing.Size(320, 300);

            portlar.SetBounds(10, 10, 190, 25);
            portlar.DropDownStyle = ComboBoxStyle.DropDownList;
            portlar.Items.AddRange(SerialPort.GetPortNames());
            if (portlar.Items.Count > 0) portlar.SelectedIndex = 0;

            baglan.SetBounds(210, 10, 100, 25);
            baglan.Text = "Baglan";
            metin.SetBounds(10, 45, 190, 25);
            metin.MaxLength = 16;
            gonder.SetBounds(210, 45, 100, 25);
            gonder.Text = "Veri Gonder";
            saat.SetBounds(10, 80, 300, 25);
            saat.Text = "PC Saatini Gonder";
            gelen.SetBounds(10, 115, 300, 175);
            gelen.Multiline = true;
            gelen.ReadOnly = true;
            gelen.ScrollBars = ScrollBars.Vertical;
            Controls.AddRange(new Control[] { portlar, baglan, metin, gonder, saat, gelen });

            baglan.Click += delegate { Baglan(); };
            gonder.Click += delegate { Yolla("V" + metin.Text); };
            saat.Click += delegate { Yolla("S" + DateTime.Now.ToString("HH':'mm':'ss")); };
            port.DataReceived += delegate
            {
                string veri = port.ReadExisting().Replace("\n", "\r\n");
                BeginInvoke((MethodInvoker)delegate { gelen.AppendText(veri); });
            };
        }

        void Baglan()
        {
            try
            {
                if (port.IsOpen) port.Close();
                else
                {
                    port.PortName = portlar.Text;
                    port.BaudRate = 9600;
                    port.Open();
                }
                baglan.Text = port.IsOpen ? "Kes" : "Baglan";
            }
            catch (Exception ex) { MessageBox.Show(ex.Message); }
        }

        void Yolla(string s)
        {
            if (port.IsOpen) port.Write(s + "\n");
            else MessageBox.Show("Once porta baglan.");
        }

        [STAThread]
        static void Main()
        {
            Application.EnableVisualStyles();
            Application.Run(new AnaForm());
        }
    }
}
