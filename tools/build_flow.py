import json
ROOT="smartbin-demo-7391"
F=[]
def node(i,t,w=(),**k):
    F.append(dict(id=i,type=t,z="tab",x=150+200*(len(F)%4),y=60+50*len(F),wires=[list(o) for o in w],**k))
logic='''const d = msg.payload, now = Date.now();
if (!d || !d.id || d.level < 0) { node.warn("Sensor fault or bad data"); return null; }
const s = context.get(d.id) || {hist: [], alerted: false};
const last = s.hist[s.hist.length - 1];
if (last && last.v - d.level > 20) s.hist = [];
s.hist.push({t: now, v: d.level}); s.hist = s.hist.slice(-20);
const a = s.hist[0];
const rate = (d.level - a.v) / ((now - a.t) / 3600000 || 1);
const eta = rate > 0 ? ((100 - d.level) / rate).toFixed(1) + " h" : "n/a";
let alert = null;
if (d.level >= 80 && !s.alerted) {
  s.alerted = true;
  alert = {topic: "Bin " + d.id + " almost full", payload: "Bin " + d.id + " is at " + d.level + "%. Please schedule pickup."};
}
if (d.level < 70) s.alerted = false;
context.set(d.id, s);
const pos = {node1: [28.6139, 77.2090], node2: [28.6150, 77.2110], node3: [28.6125, 77.2075]}; // sample: edit
const p = pos[d.id];
const map = p ? {payload: {name: d.id, lat: p[0], lon: p[1], icon: "fa-trash", iconColor: d.level >= 80 ? "red" : d.level >= 50 ? "yellow" : "green", level: d.level}} : null;
return [{topic: d.id, payload: d.level}, alert, map, {payload: d.id + ": " + d.level + "% | full in " + eta}];'''
F.append(dict(id="tab",type="tab",label="Smart Bin"))
F.append(dict(id="brk",type="mqtt-broker",name="broker",broker="broker.hivemq.com",port="1883",protocolVersion="4",keepalive="60",cleansession=True))
F.append(dict(id="ui",type="ui_tab",name="Smart Waste",icon="delete",order=1))
for g,n,o in (("g1","Fill levels",1),("g2","Trend and alerts",2)):
    F.append(dict(id=g,type="ui_group",name=n,tab="ui",order=o,disp=True,width="6"))
node("in","mqtt in",[["js"]],topic=ROOT+"/+/data",qos="0",datatype="json",broker="brk")
node("js","function",[["sw","chart"],["mail","last","dbg"],["map"],["eta"]],name="bin logic",func=logic,outputs=4)
node("sw","switch",[["ga1"],["ga2"],["ga3"]],property="topic",propertyType="msg",rules=[{"t":"eq","v":f"node{i}","vt":"str"} for i in (1,2,3)],outputs=3)
for i in (1,2,3):
    node(f"ga{i}","ui_gauge",group="g1",order=i,width=0,height=0,gtype="gage",title=f"Bin {i}",label="%",format="{{value}}",min=0,max=100,colors=["#00b500","#e6e600","#ca3838"],seg1="50",seg2="80")
node("chart","ui_chart",[[]],group="g2",order=1,width=0,height=0,label="Fill trend",chartType="line",ymin="0",ymax="100",xformat="HH:mm",removeOlder="24",removeOlderUnit="3600",legend="true",interpolate="linear")
node("eta","ui_text",group="g2",order=2,width=0,height=0,name="eta",label="Latest",format="{{msg.payload}}",layout="row-spread")
node("last","ui_text",group="g2",order=3,width=0,height=0,name="alert",label="Alert",format="{{msg.payload}}",layout="col-center")
node("ack","ui_button",[["last"]],group="g2",order=4,width=0,height=0,label="Acknowledge alert",payload="Acknowledged",payloadType="str",topic="ack")
node("mail","e-mail",server="smtp.gmail.com",port="465",secure=True,name="staff@example.com",dname="email staff")
node("dbg","debug",name="alerts",active=True,tosidebar=True,complete="payload")
node("map","worldmap",name="bin map",path="/worldmap",lat="28.6139",lon="77.2090",zoom="16")
json.dump(F,open("nodered/flow.json","w"),indent=1)
