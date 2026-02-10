<h1>ESP32 Based Gauges</h1>
<section>
    <h2>Planned Parts:</h2>
    <ul>
        <li>
            <h3>Displayed information</h3>
            <ul>
                <li>Engine Temp (ECT)</li>
                <li>Oil Pressure</li>
                <li>Battery Voltage</li>
                <li>Fuel Level</li>
                <li>Speedometer</li>
                <!-- <li>Tachometer</li> -->
            </ul>
        </li>
        <li>
            <h3>Backlight</h3>
            <ul>
                <li>RGB</li>
                <li>PWM Dimming</li>
                <li>Rotary encoder to select hue</li>
                <li>Switch for bright/dim modes</li>
            </ul>
        </li>
        <li>
            <h3>Stepper motor gauge control</h3>
            <ul>
                <li>x27.168 stepper motors</li>
                <li>DRV8834 drivers</li>
                <li>MCP23017 for extra IO</li>
            </ul>
        </li>
        <li>
            <h3>Power supply</h3>
            <ul>
                <li>
                <h4>buck converter modules</h4> 
                    <ul>
                        <li>
                        <h5>input 12V</h5>
                            <ul>
                                <li>TVS diode</li>
                                <li>+ and - ferrite beads</li>
                                <li>p-MOSFET for polarity protection</li>
                                <li>bulk decouplers</li>
                            </ul>
                        </li>
                        <li>
                        <h5>output 5V</h5>
                            <ul>
                                <li>decoupler 40µf</li>
                            </ul>
                        </li>
                    </ul>
                </li>
            </ul>
        </li>
    </ul>
</section>