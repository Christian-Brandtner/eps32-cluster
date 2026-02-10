<h1>ESP32 Based Gauges</h1>
<section>
    <h2>Description:</h2>
    <p>A project involving creating some custom automotive gauges on a budget. Originally I started this as an upgrade to the old/broken gauges in my 1985 Ranger. In addition to being much more smooth and modern, it is also less power hungry and prone to melted wires. Some 3d print and PCB files will be linked here when finished for anyone who wants to replicate this project.</p>
</section>
<section>
    <h2>Planned Parts:</h2>
    <ul>
        <li>
            <h3>Displayed Information</h3>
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
            <h3>Stepper Motor Gauge Control</h3>
            <ul>
                <li>X27.168 stepper motors</li>
                <li>DRV8834 drivers</li>
                <li>MCP23017 for extra IO</li>
            </ul>
        </li>
        <li>
            <h3>Power Supply</h3>
            <ul>
                <li>
                <h4>Buck Converter Modules</h4> 
                    <ul>
                        <li>
                        <h5>Input 12V</h5>
                            <ul>
                                <li>Fuse</li>
                                <li>TVS diode</li>
                                <li>+ and - ferrite beads</li>
                                <li>P-MOSFET for polarity protection</li>
                                <li>Bulk decouplers</li>
                            </ul>
                        </li>
                        <li>
                        <h5>Output 5V</h5>
                            <ul>
                                <li>Decoupler 40µf</li>
                            </ul>
                        </li>
                    </ul>
                </li>
            </ul>
        </li>
    </ul>
</section>