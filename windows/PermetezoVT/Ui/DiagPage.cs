using System.Text.Json.Nodes;
using PermetezoVT.Api;
using PermetezoVT.Core;

namespace PermetezoVT.Ui;

/// <summary>
/// „Diagnosztika” fül: a vezérlő teljes élő állapota (/api/state) mezőnként, a változó értékek kiemelve,
/// szűrhetően; a fontos összefoglaló felül; ISOBUS újracsatlakozás, nyugtázás.
/// </summary>
public sealed class DiagPage : UserControl
{
    private readonly Link _link;
    private readonly ListView _list = new() { Dock = DockStyle.Fill };
    private readonly TextBox _filter = new() { Width = 260, PlaceholderText = "Szűrés (pl. pressure, hw, aog, sec, edge)" };
    private readonly Label _summary = new() { Dock = DockStyle.Top, AutoSize = false, Height = 112, Padding = new Padding(10) };
    private readonly Dictionary<string, (ListViewItem Item, string Value, DateTime Changed)> _rows = new();
    private bool _paused;

    public DiagPage(Link link)
    {
        _link = link;
        Dock = DockStyle.Fill;
        BackColor = Theme.Bg;
        ForeColor = Theme.Text;
        Theme.Style(_list);
        _list.Columns.Add("Mező", 360);
        _list.Columns.Add("Érték", 320);
        _list.Columns.Add("Változott", 140);
        _summary.BackColor = Theme.Panel;
        _summary.ForeColor = Theme.Text;

        var bar = Theme.Bar();
        bar.Controls.Add(_filter);
        var pause = Theme.Btn("Megállítás", (_, _) => { });
        pause.Click += (_, _) => { _paused = !_paused; pause.Text = _paused ? "Folytatás" : "Megállítás"; };
        bar.Controls.Add(pause);
        bar.Controls.Add(Theme.Btn("Riasztások nyugtázása", async (_, _) => await _link.Cmd("ack")));
        bar.Controls.Add(Theme.Btn("Másolás a vágólapra", (_, _) =>
        {
            if (_link.State != null) Clipboard.SetText(_link.State.ToJsonString(new System.Text.Json.JsonSerializerOptions { WriteIndented = true }));
        }));
        _filter.TextChanged += (_, _) => { _list.Items.Clear(); _rows.Clear(); if (_link.State != null) Render(_link.State); };

        // AUX-N próba: a joystick gombjait helyettesíti (lenyomva tartva = gomb nyomva, felengedve = elengedve)
        var auxBar = Theme.Bar();
        auxBar.Controls.Add(Theme.Lbl("AUX-N próba:"));
        var auxFlow = new FlowLayoutPanel { Dock = DockStyle.Top, AutoSize = true, BackColor = Theme.Bg, WrapContents = true };
        for (int i = 0; i < AuxNames.Length; ++i)
        {
            int id = 29000 + i;
            var b = Theme.Btn(AuxNames[i], (_, _) => { });
            b.MouseDown += async (_, _) => await AuxSend(id, 1);
            b.MouseUp += async (_, _) => await AuxSend(id, 0);
            auxFlow.Controls.Add(b);
        }

        Controls.Add(_list);
        Controls.Add(_summary);
        Controls.Add(auxFlow);
        Controls.Add(auxBar);
        Controls.Add(bar);
        link.StateReceived += st => { if (Visible && !_paused) Render(st); };
    }

    // a pool AUX funkcióinak sorrendje (tools/pool/generate_pool.py: AUX_FUNCS, ID 29000-től)
    private static readonly string[] AuxNames =
    {
        "Főkapcsoló", "Dózis + (tartva)", "Dózis − (tartva)", "Balról zár", "Balra nyit", "Jobbra nyit", "Jobbról zár",
        "Automata szakasz", "Minden szakasz", "Bal szélszóró", "Jobb szélszóró", "Automata / kézi", "Nyugtázás",
        "Sz1", "Sz2", "Sz3", "Sz4", "Sz5", "Sz6", "Sz7", "Sz8", "Sz9", "Sz10", "Sz11", "Sz12",
        "Sz13", "Sz14", "Sz15", "Sz16", "Dózis 100%", "Fúvóka automata", "Munkalámpa", "Csepp +", "Csepp −",
    };

    private System.Windows.Forms.Timer? _auxHeld;

    private async Task AuxSend(int id, int value)
    {
        // nyomva tartás alatt 200 ms-onként „tartva” (2), mint a valódi AUX eszköz
        _auxHeld?.Stop();
        _auxHeld?.Dispose();
        _auxHeld = null;
        if (value == 1)
        {
            _auxHeld = new System.Windows.Forms.Timer { Interval = 200 };
            _auxHeld.Tick += async (_, _) => { if (_link.Client != null) await _link.Client.VtEvent("aux", id, 0, 2); };
            _auxHeld.Start();
        }
        if (_link.Client == null) return;
        var r = await _link.Client.VtEvent("aux", id, 0, (uint)value);
        if (!r.Ok && value == 1) MessageBox.Show(this, r.Error, "AUX-N");
    }

    private void Render(JsonNode st)
    {
        var s = st["status"];
        var iso = st["isobus"];
        var aog = st["aog"];
        var aux = st["aux"];
        string yn(bool v) => v ? "OK" : "nincs";
        _summary.Text =
            $"Vezérlő: {st.S("fw")} · {st.S("hw.board")} · üzemidő {s.D("uptime") / 60:F0} perc · válaszidő {_link.LatencyMs:F0} ms · " +
            $"lekérdezés {_link.Polls} (hiba {_link.Errors})\n" +
            $"ISOBUS: cím {(iso.B("claimed") ? "0x" + iso.I("address").ToString("X2") : "—")} · VT {yn(iso.B("vt_connected"))} · " +
            $"TC {yn(iso.B("tc_connected"))} · CAN {st.S("hw.can_state")} · I/O {(s.B("hw.has") ? (s.B("hw.io_ok") ? "rendben" : "HIBA") : "nincs kimenet")} · " +
            $"kimenetek {(s.B("hw.en") ? "engedélyezve" : "letiltva")}\n" +
            $"AgOpenGPS: {(aog == null ? "—" : !aog.B("enabled") ? "kikapcsolva" : aog.B("connected") ? "kapcsolódva" : "nincs forgalom")} · " +
            $"IP {aog.S("ip", "—")} · sebesség {s.S("speed_src")} {s.D("speed"):F1} km/h · átfolyás {s.D("flow_lpm"):F1}/{s.D("target_lpm"):F1} l/min · " +
            $"nyomás {s.D("pressure"):F1} bar ({(s.B("p_measured") ? "mért" : "elméleti")}) · PWM {s.D("pwm"):F1} %\n" +
            $"AUX-N: {aux.I("functions")} funkció · {aux.I("devices")} eszköz, {aux.I("assigned")} hozzárendelés · " +
            $"gombjelzés {aux.I("events")}, művelet {aux.I("actions")} · mentés {aux.I("stores")} · hiba {aux.I("failures")}" +
            (aux.I("failures") > 0 ? $" (0x{aux.I("last_failure"):X})" : "");

        var flat = new List<(string, string)>();
        Flatten(st, "", flat);
        var f = _filter.Text.Trim();
        var now = DateTime.Now;
        _list.BeginUpdate();
        foreach (var (path, value) in flat)
        {
            if (f.Length > 0 && !path.Contains(f, StringComparison.OrdinalIgnoreCase)) continue;
            if (!_rows.TryGetValue(path, out var row))
            {
                var it = new ListViewItem(new[] { path, value, "" }) { BackColor = Theme.Panel, ForeColor = Theme.Text };
                _list.Items.Add(it);
                _rows[path] = (it, value, DateTime.MinValue);
                continue;
            }
            if (row.Value != value)
            {
                row.Item.SubItems[1].Text = value;
                row.Item.SubItems[2].Text = now.ToString("HH:mm:ss.f");
                _rows[path] = (row.Item, value, now);
            }
            var age = (now - _rows[path].Changed).TotalSeconds;
            row.Item.BackColor = age < 1.5 ? Color.FromArgb(106, 84, 32) : Theme.Panel;
        }
        _list.EndUpdate();
    }

    public static void Flatten(JsonNode? n, string prefix, List<(string, string)> out_)
    {
        switch (n)
        {
            case JsonObject o:
                foreach (var kv in o) Flatten(kv.Value, prefix.Length == 0 ? kv.Key : prefix + "." + kv.Key, out_);
                break;
            case JsonArray a:
                if (a.All(x => x is JsonValue) && a.Count <= 8)
                {
                    out_.Add((prefix, string.Join(" | ", a.Select(x => x?.ToJsonString() ?? "null"))));
                    break;
                }
                for (int i = 0; i < a.Count; ++i) Flatten(a[i], prefix + "." + i, out_);
                break;
            case null:
                out_.Add((prefix, "null"));
                break;
            default:
                out_.Add((prefix, n.ToJsonString().Trim('"')));
                break;
        }
    }
}
