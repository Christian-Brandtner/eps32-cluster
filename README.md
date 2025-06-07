<h1>Custom ESP32 Gauges</h1>
<section>
  <h2>Speedometer</h2>
  <p>A 7-segment display outputting speed determined using a Hall Effect sensor and neodymium magnets on the driveshaft</p>
</section>
<section>
  <h2>Tachometer</h2>
  <p>A 7-segment display outputting engine RPM calculated using the PIP pulses from the crankshaft position sensor that's part of Ford's old TFI ignition system</p>
</section>
<section>
  <h2>Fuel level</h2>
  <p>A switched 7-segment display outputting fuel level in percentage calculated based on a properly scaled signal from the Fuel Sending Unit (FSU). Uses same display as tachometer, button press to switch between inputs.</p>
</section>
<section>
  <h2>Other</h2>
  <ul>
    <li>Listen to SPOUT and PIP to diagnose spark timing issues</li>
    <li>Sense voltage from places such as headlights to determine whether they're on for future Raspberry Pi display output</li>
    <li>Sense grounding for door jam switch. Determine door position and power Pi when opened</li>
    <li>Sense turn signal voltages for future turn signal digital indicators</li>
    <li>MAP sensor input for diagnostics</li>
    <li>Logic for handling diagnostic code output from EEC-IV systems</li>
  </ul>
</section>
