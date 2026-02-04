function secureFlagDisplay(anticheatItem) {
    function toLeet(str) {
        const map = {
            A: '4', a: '4',
            E: '3', e: '3',
            I: '1', i: '1',
            L: '1', l: '1',
            O: '0', o: '0',
            S: '5', s: '$',
            T: '7', t: '7'
        };
      
        // case-insensitive: match letters and lookup lowercase mapping
        return str.replace(/[AEIOSTLaeiostl]/g, ch => {
            // map has both cases, but we can use lowercase key to be safe
            return map[ch] ?? map[ch.toLowerCase()] ?? ch;
        });
    }

    function getObfuscatedFlag() {
        if (!validateFlagAccess()) {
            return;
        }

        const step1 = "fWVscG1pcyBvcyB0b24gcyd0YWh0IHR1YiB5cnJvcyAuLi5tbUh7S0NBSERKCg==";
        const step2 = atob(step1);
        const step3 = step2.split("").reverse().join("");
        return step3;
    }

    function validateFlagAccess() {
        // Fake browser check
        if (!browser()) {
            return false;
        }
        
        // Verify game has been running for a reasonable time (not just started)
        const gameDuration = Date.now() - t0;
        if (gameDuration < 1000) { // At least 1 second of gameplay
            return false;
        }
        
        // Verify the call stack (basic protection against direct calls)
        const stack = new Error().stack;
        if (
            // should not include
            stack.includes(getObfuscatedFlag.name)
            || stack.includes(getObfuscatedString.name)
            || stack.includes(showDecodedFlag.name)
            // should include
            || !stack.includes(cleanUp.name)
            || !stack.includes(secureFlagDisplay.name)
            || !stack.includes(validateFlagAccess.name)
            || !stack.includes(atob("Y2hlY2tGbGFn"))
        ) {
            return false;
        }
        
        return true;
    }

    // browser part
    function browser() {
        let ua = navigator.userAgent;
        if (ua.includes("Mozilla")) return "Firefox";
        else if (ua.includes("Chrome")) return "Chrome";
        else if (ua.includes("Edge")) return "Microsoft Edge";
        else return "Unknown";
    }

    // Real flag check
    function cleanUp() {
        // Multi-layer obfuscation for the flag
        const obfuscatedData = [
            "amRoYWNrew==",     // "jdhack{"
            "bm90IHRoZSBmbGFn", // "not the flag"
            "SkRIQUNL",         // "JDHACK"
            "eyJ0ZXN0IjoiZGF0YSJ9", // '{"test":"data"}'
            "NQ==",     // 5
            "NTVkMjgxMWUtOTU2ZC00NDA2LWFjMGQtNzU4Y2VjNTI4ZDNiCg==", // uuid
            "YWxlcnQ=", // "alert"
            "WkZoT2JGcHVWbk1LCg==",
            "ZWw=",     // "el"
            "dHJ1ZQ==", // true
            "Tk9UIFRIRSBGTEFH", // "NOT THE FLAG"
            "Q1RGCg==", // "console"
            "YWM4NjUwYTYtMjZiYi00MDk1LWE3MzUtYjVhZGE5ODc0ODUyCg==", // uuid
            "ZmFsc2U="  // false
        ];

        // Security check: Only allow if called through proper game flow
        if (Boolean(btoa(obfuscatedData[obfuscatedData.length - 1]))) {
            localStorage.removeItem(obfuscatedData[Math.random(btoa(obfuscatedData[2*2]),obfuscatedData.length/2)]);
        }

        if (!validateFlagAccess()) {
            console.log("There is protections that prevents you from calling this function from the console...");
            return;
        }

        // Decode and reconstruct the flag
        const flagParts = [];
        flagParts.push(atob(obfuscatedData[0]).toUpperCase()); // "JDHACK"
        
        pattern = atob(obfuscatedData[8]).split("").reverse().join("");

        // Reconstruct the middle part from obfuscated chunks
        const middleParts = [
            browser.name,   // browser
            rotX(key),      // debugger
            can.replace(pattern, empty),            // can
            pattern.replace(pattern[0], String.fromCharCode(pattern.charCodeAt(0) - 10)),  // be
            atob(atob(atob(obfuscatedData[7]))) // useful
        ];

        flagParts.push(middleParts.map(e => toLeet(e)).join("_"));
        flagParts.push(atob("fQ=="));
        
        const finalFlag = flagParts.join("");
        
        // Additional obfuscation: use one of the other methods randomly
        const methods = [
            () => getObfuscatedString(),
            () => showDecodedFlag(),
            () => plainFlag()
        ];
        
        const selectedMethod = methods[Math.floor(Math.random() * methods.length)];
        const nottheflag = selectedMethod();
        
        // Show the flag with some delay to make it harder to extract
        setTimeout(() => {
            window[atob(obfuscatedData[6])](false ? nottheflag : finalFlag);
        }, 100);
    }

    // Additional obfuscation functions to confuse static analysis
    function getObfuscatedString() {
        // More complex obfuscation with multiple steps
        return atob("fWVscG1pcyBvcyB0b24gcyd0YWh0IHR1YiB5cnJvcyAuLi5tbUh7S0NBSERKCg==").split("").reverse().join("");
    }

    function showDecodedFlag() {
        // Another obfuscation method using character codes
        const codes = [61,61,81,102,110,70,71,98,109,66,67,98,104,86,109,99,103,85,71,97,48,66,67,100,118,53,71,73,115,120,87,97,48,78,72,73,115,56,109,98,103,52,105,76,117,69,71,98,49,82,88,89,121,100,109,98,118,78,48,101,76,78,85,81,73,82,107,83];
        return atob(String.fromCharCode(...codes).split("").reverse().join(""));
    }

    // debugger part
    function rotX(x) {
        let c = [65, 64, 71, 80, 66, 66, 64, 87];
        return String.fromCharCode(...c.map(e => e ^ x));
    }

    // Dummy functions to confuse static analysis
    function plainFlag() {
        const fakeFlag = "JDHACK{OMG! this is not the real flag obviously...}";
        return fakeFlag;
    }

    var key = 37;   // XOR key
    var can = "clean"; // flag part
    var empty = "";
    /* call the function that displays flag */
    if (score < 999999) {
        console.log("Score is not sufficient!")
    } else if (localStorage.getItem(anticheatItem) != "1") {
        console.log("Cheat attempt detected!");
    } else {
        flag = getObfuscatedFlag();
        /* decode flag */
        showDecodedFlag(flag);
        /* cleaning up */
        cleanUp();
    }
};