package jp.nagohiyo.care_of_way;

import dev.axmol.lib.AxmolActivity;

public final class AppActivity extends AxmolActivity {
    static {
        // Axmol's template preloads the shared C++ runtime for Android emulators.
        System.loadLibrary("c++_shared");
    }
}
