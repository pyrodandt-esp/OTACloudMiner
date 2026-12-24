const char PAGE_MAIN[] PROGMEM = R"=====(

<!DOCTYPE html>
<html lang="en" class="js-focus-visible">
  
<head>
  <title>Miner Control</title>

</head>

  <style>
    table {
      position: relative;
      width:100%;
      border-spacing: 1px;
      border:outset 1px #000;
    }
    tr {
      border: 1px solid white;
      font-family: "Verdana", "Arial", sans-serif;
      font-size: 20px;
    }
    th {
      height: 20px;
      padding: 3px 15px;
      background-color: #AAAAAA;
      color: #111111 !important;
      }
    td {
      height: 20px;
      padding: 3px 15px;
    }
    .tabledata {
      font-size: 50px;
      position: relative;
      padding-left: 5px;
      padding-top: 25px;
      height:   50px;
      border-radius: 5px;
      color: #FFFFFF;
      line-height: 20px;
      transition: all 200ms ease-in-out;
      background-color: #00AA00;
    }
    .fanrpmslider {
      width: 30%;
      height: 55px;
      outline: none;
      height: 25px;
    }
    .bodytext {
      font-family: "Verdana", "Arial", sans-serif;
      font-size: 30px;
      text-align: left;
      font-weight: light;
      border-radius: 5px;
      display:inline;
    }
    .navbar {
      width: 100%;
      height: 50px;
      margin: 0;
      padding: 10px 0px;
      background-color: #FFF;
      color: #000000;
      border-bottom: 5px solid #293578;
    }
    .fixed-top {
      position: fixed;
      top: 0;
      right: 0;
      left: 0;
      z-index: 1030;
    }
    .navtitle {
      float: left;
      height: 40px;
      font-family: "Verdana", "Arial", sans-serif;
      font-size: 30px;
      font-weight: bold;
      line-height: 50px;
      padding-left: 20px;
    }
   .navheading {
     position: fixed;
     left: 60%;
     height: 40px;
     font-family: "Verdana", "Arial", sans-serif;
     font-size: 15px;
     font-weight: bold;
     line-height: 20px;
     padding-right: 20px;
   }
   .navdata {
      justify-content: flex-end;
      position: fixed;
      left: 65%;
      height: 40px;
      font-family: "Verdana", "Arial", sans-serif;
      font-size: 15px;
      font-weight: bold;
      line-height: 20px;
      padding-right: 20px;
   }
   .navheading2 {
     position: fixed;
     left: 30%;
     height: 40px;
     font-family: "Verdana", "Arial", sans-serif;
     font-size: 15px;
     font-weight: bold;
     line-height: 20px;
     padding-right: 20px;
   }
   .navdata2 {
      justify-content: flex-end;
      position: fixed;
      left: 38%;
      height: 40px;
      font-family: "Verdana", "Arial", sans-serif;
      font-size: 15px;
      font-weight: bold;
      line-height: 20px;
      padding-right: 20px;
   }
    .bootinfoLabel {
      left: 1%;
      font-family: "Verdana", "Arial", sans-serif;
      font-weight: bold;
      font-size: 20px;
      line-height: 25px;
      padding: 20px 10px 0px 10px;
      color: #000000;
    }
    .bootinfoData {
      left: 10%;
      font-family: "Verdana", "Arial", sans-serif;
      font-weight: bold;
      font-size: 20px;
      line-height: 25px;
      padding: 20px 10px 0px 10px;
      color: #000000;
    }
    .heading {
      font-family: "Verdana", "Arial", sans-serif;
      font-weight: normal;
      font-size: 40px;
      text-align: left;
    }
  
    .btn {
      background-color: #444444;
      border: none;
      color: white;
      padding: 10px 20px;
      text-align: center;
      text-decoration: none;
      display: inline-block;
      font-size: 20px;
      margin: 4px 2px;
      cursor: pointer;
    }
    .foot {
      font-family: "Verdana", "Arial", sans-serif;
      font-size: 20px;
      position: relative;
      height:   30px;
      text-align: center;   
      color: #AAAAAA;
      line-height: 20px;
    }
    .container {
      max-width: 1800px;
      margin: 0 auto;
    }
    table tr:first-child th:first-child {
      border-top-left-radius: 5px;
    }
    table tr:first-child th:last-child {
      border-top-right-radius: 5px;
    }
    table tr:last-child td:first-child {
      border-bottom-left-radius: 5px;
    }
    table tr:last-child td:last-child {
      border-bottom-right-radius: 5px;
    }
    
  </style>

  <body style="background-color: #efefef"">
    <header>
      <div class="navbar fixed-top">
          <div class="container">
            <div class="navtitle">Miner Control</div>

            <div class="navheading2">Sunrise</div>
            <div class="navdata2" id = "sunrise">mm/dd/yyyy</div>
            <div class="navheading">Date</div>
            <div class="navdata" id = "date">mm/dd/yyyy</div>
            <br>
            <div class="navheading2">Sunset</div>
            <div class="navdata2" id = "sunset">00:00:00</div>
            <div class="navheading">Time</div>
            <div class="navdata" id = "time">00:00:00</div>
            <br>
            <div class="navheading2">Boot Time</div>
            <div class="navdata2" id = "boottime"></div>
            <div class="navheading">GitVer</div>
            <div class="navdata" id = "GitVer"></div>
            

          </div>
      </div>
    </header>
    

  
 
    <style>
    table, td, th {
      border: 1px solid black;
    }

    table {
      table-layout: fixed; /* Forces columns to strictly obey defined widths */
      border-collapse: collapse;
      width: 80%;
    }

    td {
      height: 35px;
      vertical-align: middle;
    }
    </style>
   
    <table>
      <tr>
        <th style="width: 35%;">Controlled Circuit</th>
        <th style="width: 15%;">On Voltage</th>
        <th style="width: 15%;">Solar Offset</th>
        <th style="width: 15%;">Off Voltage</th>
        <th style="width: 15%;">Solar Offset</th>
        <th style="width: 15%;">SOC reference</th>
      </tr>
      <tr>
        <td>Miners 1 server <span id="M1R" style="color: #1111FF; font-size:35px;">&#9679;</span>
                             &nbsp;&nbsp;<span id="M1D" style="font-size:20px;"></span>

        </td>
        <td><span id = "M1G"></span></td> 
        <td><span id = "M1A"></span></td>
        <td><span id = "M1S"></span></td>
        <td><span id = "M1B"></span></td>
        <td>51.2v=20%</td>
      </tr>
      <tr>
        <td>Miners 1 setting</td>
        <td><input type="number" id="M1Start" style="font-size: 20px; width: 80px;" min="51.50" max="54.50" step="0.01"
             onchange="SaveM1Start(this.value)">
        </td>
        <td><input type="number" id="M1StartSol" style="font-size: 20px; width: 55px;"  value = 0 step="15"
             onchange="SaveStartSol(1,this.value)">
        </td>
        <td><input type="number" id="M1Stop" style="font-size: 20px; width: 80px;"  min="51.00" max="54.50" step="0.01"
             onchange="SaveM1Stop(this.value)">
        </td>
        <td><input type="number" id="M1StopSol" style="font-size: 20px; width: 60px;"  value = 0 step="15"
             onchange="SaveStopSol(1,this.value)">
        </td>
        <td>51.5v=30%</td>
      </tr>
      <tr style="background-color: #6bc7a4;">
        <td>Miners 1 AC Power</td> 
        <td>Amps <span id="M1Amps"></span></td> 
        <td>Watts <span id="M1Watts"></span></td>
        <td></td>
        <td></td>
        <td>52.0v=40%</td>
      </tr>
      <tr>
        <td>Miners 2 server <span id="M2R" style="color: #1111FF; font-size:35px;">&#9679;</span>
                            &nbsp;&nbsp;<span id="M2D" style="font-size:20px;"></span>
        </td>
        <td><span id = "M2G"></span></td>
        <td><span id = "M2A"></span></td>
        <td><span id = "M2S"></span></td>
        <td><span id = "M2B"></span></td>
        <td>52.2v=50%</td>
      </tr>
      <tr>
        <td>Miners 2 setting</td>
        <td><input type="number" id="M2Start" style="font-size: 20px; width: 80px;"  min="51.50" max="54.50" step="0.01"
             onchange="SaveM2Start(this.value)">
        </td>
        <td><input type="number" id="M2StartSol" style="font-size: 20px; width: 55px;"  value = 0 step="15"
             onchange="SaveStartSol(2,this.value)">
        </td>
        <td><input type="number" id="M2Stop" style="font-size: 20px; width: 80px;"  min="51.00" max="54.50" step="0.01"
             onchange="SaveM2Stop(this.value)">
        </td>
        <td><input type="number" id="M2StopSol" style="font-size: 20px; width: 60px;"  value = 0 step="15"
             onchange="SaveStopSol(2,this.value)">
        </td>
        <td>52.3v=60%</td>
      </tr>
      <tr style="background-color: #6bc7a4;">
        <td>Miners 2 AC Power</td> 
        <td>Amps <span id="M2Amps"></span></td> 
        <td>Watts <span id="M2Watts"></span></td>
        <td></td>
        <td></td>
        <td>52.8v=70%</td>
      </tr>
      <tr>
        <td>Miners 3 server <span id="M3R" style="color: #1111FF; font-size:35px;">&#9679;</span>
                            &nbsp;&nbsp;<span id="M3D" style="font-size:20px;"></span>
        </td>
        <td><span id = "M3G"></span></td>
        <td><span id = "M3A"></span></td>
        <td><span id = "M3S"></span></td>
        <td><span id = "M3B"></span></td>
        <td>53.1v=80%</td>
      </tr>
      <tr>
        <td>Miners 3 setting</td>
        <td><input type="number" id="M3Start" style="font-size: 20px; width: 80px;"  min="51.50" max="54.50" step="0.01"
             onchange="SaveM3Start(this.value)"></td>
        <td><input type="number" id="M3StartSol" style="font-size: 20px; width: 55px;"  value = 0 step="15"
             onchange="SaveStartSol(3,this.value)">
        </td>
        <td><input type="number" id="M3Stop" style="font-size: 20px; width: 80px;"  min="51.00" max="54.50" step="0.01"
             onchange="SaveM3Stop(this.value)">
        </td>
        <td><input type="number" id="M3StopSol" style="font-size: 20px; width: 60px;"  value = 0 step="15"
             onchange="SaveStopSol(3,this.value)">
        </td>
        <td>53.6v=90%</td>
      </tr>
      <tr style="background-color: #6bc7a4;">
        <td>Miners 3 AC Power</td> 
        <td>Amps <span id="M3Amps"></span></td> 
        <td>Watts <span id="M3Watts"></span></td>
        <td></td>
        <td></td>
        <td>54.4-58.4v=100%</td>
      </tr>
    </table>

    <br>
    <br>
    
    <table>
      <tr>
        <td style="width: 40%;">
          <table border="1" style="width: 100%;">
            <tr>
              <th>Battery Voltage</th>
              <td align="center"><div id = "BatteryVolts"></div></td>
            </tr>
            <tr> 
              <th>Save Parms to N.V.M.</th>
              <td align="center"><button onclick="ButtonSaveSettings()" title="Saves 7 working values from the screen">Save Settings</button></td>
            </tr>
            <tr>
              <th>Adj. Volt Sensor (2.40 typ)</th>
              <td><input type="number" id="SensorFactor" style="font-size: 20px;"
                  step="0.001" min="2.000" max="3.000"
                  onchange="SaveSensorTweak(this.value)">
                  <button onclick="ButtonLoadSensorParm()">Load Sensor Parm</button>
              </td>
            </tr>
            <tr> 
              <th>Simulated Battery</th>
              <td><input type="number" id="SimBattery" style="font-size: 20px; width: 80px;" value="51.20" step="0.10"
                  onchange="SaveFakeBattery(this.value)" title="Use this control in conjunction with CPU board jumper to simulate battery cycle">
              </td>
            </tr>
            <tr> 
              <th>Email option</th>
              <td><input type="number" id="EmailCode" style="font-size: 20px; width: 80px;" value="0"
                  onchange="SaveEmail(this.value)" title="Dan,Steve 1 <BR> summary, 2 verbose, 0 none">
              </td>
            </tr>
            <tr>
              <td style="text-align: center;">
                <button type="button" id = "btn0" onclick="ButtonViewLog()">View Log</button>
              </td>
              <td style="text-align: center;">
                <button type="button" id = "btn1" onclick="ButtonViewPrev()">View Prev</button>
              </td>
            </tr>
          </table>
        </td>
        <td style="width: 10%;">
           PV amps: <div id = "PVi1"></div>
        </td>
        <td style="width: 50%; text-align: center;">
          <canvas id="myCanvas" width="400" height="300">
            Your browser does not support the HTML canvas tag.
          </canvas>
        </td>  
      </tr>  
    </table>

    <div id = "logfile"></div>
    <div id = "prevlogfile"></div>
 
 </main>

  <footer div class="foot" id = "temp" >Crypto Miner Web Page. 1.1a</div></footer>

  </body>

  <script type = "text/javascript">
  
    // global variable visible to all java functions would go here

    function GetTime( ) {
      var dt = new Date();
      var xhttp = new XMLHttpRequest();
      xhttp.onreadystatechange = function() {
        if (this.readyState == 4 && this.status == 200) {
          document.getElementById("time").innerHTML = this.responseText;
          document.getElementById("date").innerHTML = dt.toLocaleDateString();
        }
      };
      xhttp.open("GET", "/time", true);
      xhttp.send();
    }

    function GetBootTime(){  
      fetch("/boottime").then(response => response.text()).then(data => {
        document.getElementById("boottime").innerHTML = data;
      });
    } 

    function GetXML( ) {
      var xhttp = new XMLHttpRequest();
      xhttp.onreadystatechange = function() {
        if (this.readyState == 4 && this.status == 200) {
          var xmlResponse = this.responseXML;
          //console.log(xmlResponse);
  
          response(xmlResponse);
        }
      };
      xhttp.open("GET", "/xml", true);
      xhttp.send();
    }

    //Steve new functions
    function ButtonViewLog() {
      var xhttp = new XMLHttpRequest(); 
      xhttp.onreadystatechange = function() {
        if (this.readyState == 4 && this.status == 200) {
          document.getElementById("logfile").innerHTML = this.responseText;
        }
      }
      xhttp.open("GET", "BUTTON_ViewLog", true);
      xhttp.send();
    }

    function ButtonViewPrev() {
      var xhttp = new XMLHttpRequest(); 
      xhttp.onreadystatechange = function() {
        if (this.readyState == 4 && this.status == 200) {
          document.getElementById("prevlogfile").innerHTML = this.responseText;
        }
      }
      xhttp.open("GET", "BUTTON_ViewPrev", true);
      xhttp.send();
    }

    function SaveStartSol(MineID,value) {
      var xhttp = new XMLHttpRequest(); 
      xhttp.open("PUT", "UPDATE_StartSol?VALUE="+MineID+","+value, true);
      xhttp.send();
    }
    function SaveStopSol(MineID,value) {
      var xhttp = new XMLHttpRequest(); 
      xhttp.open("PUT", "UPDATE_StopSol?VALUE="+MineID+","+value, true);
      xhttp.send();
    }

    function SaveM1Start(value) {
      var xhttp = new XMLHttpRequest(); 
      xhttp.open("PUT", "UPDATE_M1Start?VALUE="+value, true);
      xhttp.send();
    }
    function SaveM1Stop(value) {
      var xhttp = new XMLHttpRequest(); 
      xhttp.open("PUT", "UPDATE_M1Stop?VALUE="+value, true);
      xhttp.send();
    }
    function SaveM2Start(value) {
      var xhttp = new XMLHttpRequest(); 
      xhttp.open("PUT", "UPDATE_M2Start?VALUE="+value, true);
      xhttp.send();
    }
    function SaveM2Stop(value) {
      var xhttp = new XMLHttpRequest(); 
      xhttp.open("PUT", "UPDATE_M2Stop?VALUE="+value, true);
      xhttp.send();
    }
    function SaveM3Start(value) {
      var xhttp = new XMLHttpRequest(); 
      xhttp.open("PUT", "UPDATE_M3Start?VALUE="+value, true);
      xhttp.send();
    }
    function SaveM3Stop(value) {
      var xhttp = new XMLHttpRequest(); 
      xhttp.open("PUT", "UPDATE_M3Stop?VALUE="+value, true);
      xhttp.send();
    }

    function SaveFakeBattery(value) {
      var xhttp = new XMLHttpRequest(); 
      xhttp.open("PUT", "UPDATE_SimBAT?VALUE="+value, true);
      xhttp.send();
    }
    function SaveSensorTweak(value) {
      var xhttp = new XMLHttpRequest(); 
      xhttp.open("PUT", "UPDATE_SensorTweak?VALUE="+value, true);
      xhttp.send();
    }

    //Save paremeters Steve
    function ButtonSaveSettings() {
      var xhttp = new XMLHttpRequest(); 
      xhttp.open("PUT", "SAVE_PARMS", false);
      xhttp.send();
    }

    function ButtonLoadSensorParm() {
      var xhttp = new XMLHttpRequest(); 
      xhttp.onreadystatechange = function() {
        if (this.readyState == 4 && this.status == 200) {
          document.getElementById("SensorFactor").value = this.responseText;
        }
      }
      xhttp.open("GET", "LOAD_PARMS", true);
      xhttp.send(); 
    }

    // function to handle the response from the ESP, parses XML string and updates screen values
    function response(xmlResponse){
      var message;
      var barwidth;
      var currentsensor;
      //var xmlResponse;
      var xmldoc;
      var dt = new Date();
      var color = "#e8e8e8";
     
      // get the xml stream
      //xmlResponse=xmlHttp.responseXML;
      //console.log(xmlResponse + " xml");
  

      //M1R
      xmldoc = xmlResponse.getElementsByTagName("M1R"); 
      message = xmldoc[0].firstChild.nodeValue;
      barwidth = 80;
      if (message == "true"){
        document.getElementById("M1R").style.color="#00AA00"; 
       }else{
        document.getElementById("M1R").style.color="#AA0000"; 
       }
      //M2R
      xmldoc = xmlResponse.getElementsByTagName("M2R"); 
      message = xmldoc[0].firstChild.nodeValue;
      barwidth = 80;
      if (message == "true"){
        document.getElementById("M2R").style.color="#00AA00"; 
       }else{
        document.getElementById("M2R").style.color="#AA0000"; 
       }
      //M3R
      xmldoc = xmlResponse.getElementsByTagName("M3R"); 
      message = xmldoc[0].firstChild.nodeValue;
      barwidth = 80;
      if (message == "true"){
        document.getElementById("M3R").style.color="#00AA00"; 
       }else{
        document.getElementById("M3R").style.color="#AA0000"; 
       }
   
      //Sunrise & Sunset
      xmldoc = xmlResponse.getElementsByTagName("SR"); 
      message = xmldoc[0].firstChild.nodeValue;
      barwidth = 80;
      document.getElementById("sunrise").innerHTML=message;
      document.getElementById("sunrise").style.width=(barwidth+"%");

      xmldoc = xmlResponse.getElementsByTagName("SS"); 
      message = xmldoc[0].firstChild.nodeValue;
      barwidth = 80;
      document.getElementById("sunset").innerHTML=message;
      document.getElementById("sunset").style.width=(barwidth+"%");


     //Github Version
      xmldoc = xmlResponse.getElementsByTagName("GitVer"); 
      message = xmldoc[0].firstChild.nodeValue;
      barwidth = 80;
      document.getElementById("GitVer").innerHTML=message;
      document.getElementById("GitVer").style.width=(barwidth+"%");


      //PV amps
      xmldoc = xmlResponse.getElementsByTagName("PVi1"); 
      message = xmldoc[0].firstChild.nodeValue;
      barwidth = 80;
      document.getElementById("PVi1").innerHTML=message;
      document.getElementById("PVi1").style.width=(barwidth+"%");


      //Battery Voltage
      xmldoc = xmlResponse.getElementsByTagName("BVS"); 
      message = xmldoc[0].firstChild.nodeValue;
      barwidth = 80;
      document.getElementById("BatteryVolts").innerHTML=message;
      document.getElementById("BatteryVolts").style.width=(barwidth+"%");

      //Bmode....battery normal mode, 1...simulated battery=0
      xmldoc = xmlResponse.getElementsByTagName("Bmode"); 
      message = xmldoc[0].firstChild.nodeValue;
      barwidth = 80;
      if (message == "true"){
        document.getElementById("SimBattery").style.backgroundColor="#000000"; //black 
       }else{
        document.getElementById("SimBattery").style.backgroundColor="#CCFFCC"; //light green
       }

      //AC Power 6
      xmldoc = xmlResponse.getElementsByTagName("ACP6"); 
      message = xmldoc[0].firstChild.nodeValue;
      const [M1Amps,M2Amps,M3Amps,M1Watts,M2Watts,M3Watts] = message.split(',');

      document.getElementById("M1Amps").innerHTML = M1Amps; //AC amps
      document.getElementById("M2Amps").innerHTML = M2Amps; 
      document.getElementById("M3Amps").innerHTML = M3Amps;
      document.getElementById("M1Watts").innerHTML = M1Watts; //AC watts
      document.getElementById("M2Watts").innerHTML = M2Watts; 
      document.getElementById("M3Watts").innerHTML = M3Watts; 
     

      //Main9
      xmldoc = xmlResponse.getElementsByTagName("Main9"); 
      message = xmldoc[0].firstChild.nodeValue;
      const [M1G,M1A,M1S,M1B, M2G,M2A,M2S,M2B, M3G,M3A,M3S,M3B, M1D,M2D,M3D] = message.split(',');
      document.getElementById("M1G").innerHTML = M1G;
      document.getElementById("M1A").innerHTML = M1A; //offset
      document.getElementById("M1S").innerHTML = M1S;
      document.getElementById("M1B").innerHTML = M1B; //offset
      document.getElementById("M2G").innerHTML = M2G;
      document.getElementById("M2A").innerHTML = M2A; //offset
      document.getElementById("M2S").innerHTML = M2S;
      document.getElementById("M2B").innerHTML = M2B; //offset
      document.getElementById("M3G").innerHTML = M3G;
      document.getElementById("M3A").innerHTML = M3A; //offset
      document.getElementById("M3S").innerHTML = M3S;
      document.getElementById("M3B").innerHTML = M3B; //offset
      document.getElementById("M1D").innerHTML = M1D; //duration
      document.getElementById("M2D").innerHTML = M2D;
      document.getElementById("M3D").innerHTML = M3D;
      
      document.getElementById("M1Amps").innerHTML = M1Amps; //AC amps
      document.getElementById("M2Amps").innerHTML = M2Amps; 
      document.getElementById("M3Amps").innerHTML = M3Amps;
      

      if (document.getElementById("M1Start").value == ""){
        document.getElementById("M1Start").value=M1G;
      }
      if (document.getElementById("M1StartSol").value == "0"){
        document.getElementById("M1StartSol").value=M1A;
      }   
      if (document.getElementById("M1Stop").value == ""){
        document.getElementById("M1Stop").value=M1S;
      }  
      if (document.getElementById("M1StopSol").value == "0"){
        document.getElementById("M1StopSol").value=M1B;
      }   
      if (document.getElementById("M2Start").value == ""){
        document.getElementById("M2Start").value=M2G;
      }  
      if (document.getElementById("M2StartSol").value == "0"){
        document.getElementById("M2StartSol").value=M2A;
      }   
      if (document.getElementById("M2Stop").value == ""){
        document.getElementById("M2Stop").value=M2S;
      }  
      if (document.getElementById("M2StopSol").value == "0"){
        document.getElementById("M2StopSol").value=M2B;
      }   
      if (document.getElementById("M3Start").value == ""){
        document.getElementById("M3Start").value=M3G;
      }  
      if (document.getElementById("M3StartSol").value == "0"){
        document.getElementById("M3StartSol").value=M3A;
      }   
      if (document.getElementById("M3Stop").value == ""){
        document.getElementById("M3Stop").value=M3S;
      }  
      if (document.getElementById("M3StopSol").value == "0"){
        document.getElementById("M3StopSol").value=M3B;
      }   
        
      //Draw Slope Line
      xmldoc = xmlResponse.getElementsByTagName("Bslope"); 
      message = xmldoc[0].firstChild.nodeValue;
      const canvas = document.getElementById("myCanvas");
      const ctx = canvas.getContext("2d");
      //function drawLineWithSlope(x1, y1, slope, x2) {
      // Calculate corresponding y2 using point-slope form: y - y1 = m(x - x1)
      var drawColor = "#1780bd"; //zero is blue
      const x1 = 0;
      const y1 = 150;
      const slope = message;
      const x2 = 400;
      const y2 = 300-(y1 + slope * (x2 - x1)); //300 is canvas height, subtract to flip 0,0
      ctx.clearRect(0, 0, canvas.width, canvas.height);
      ctx.beginPath();
      ctx.moveTo(x1, y1);       // Start point
      ctx.lineTo(x2, y2);       // End point based on slope
      if (message < 0){
        drawColor = "#bd1717"; //red
      }
      if (message > 0){
        drawColor = "#32a852"; //green
      }
      ctx.strokeStyle = drawColor; 
      ctx.lineWidth = 5;
      ctx.stroke();             // Render the line
      //set font & color for text
      ctx.font = "bold 20px Arial";   // Sets size and font family
      ctx.fillStyle = drawColor;      
      ctx.fillText(message + "  Charge/Discharge Trend", 5, 20);

    }  //end of response() processing XML string, runs several times per second

     window.addEventListener('load', () => {
      GetBootTime();
      //add other function calls for one time load
    });

     setInterval(function ( ) {
       GetTime();
       GetXML();
     }, 500) ;

     // window.onload = GetXML; //could be used for troubleshooting, one time load of XML data
     

  </script>
</html>

)=====";
