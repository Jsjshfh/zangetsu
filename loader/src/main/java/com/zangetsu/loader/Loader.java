package com.zangetsu.loader;

import android.content.Context;
import de.robv.android.xposed.IXposedHookLoadPackage;
import de.robv.android.xposed.XposedBridge;
import de.robv.android.xposed.callbacks.XC_LoadPackage;
import java.io.File;
import java.io.FileOutputStream;
import java.io.InputStream;

public class Loader implements IXposedHookLoadPackage {

    private static final String TARGET = "com.axlebolt.standoff2";
    private static final String LIB_NAME = "libzangetsu.so";

    @Override
    public void handleLoadPackage(XC_LoadPackage.LoadPackageParam lpparam) throws Throwable {
        if (!lpparam.packageName.equals(TARGET)) return;

        try {
            Class<?> activityThread = lpparam.classLoader.loadClass("android.app.ActivityThread");
            Context ctx = (Context) activityThread
                    .getMethod("currentApplication")
                    .invoke(null);

            if (ctx == null) {
                XposedBridge.log("Zangetsu: ctx is null");
                return;
            }

            File out = new File(ctx.getFilesDir(), LIB_NAME);
            if (!out.exists() || out.length() == 0) {
                InputStream is = ctx.getAssets().open(LIB_NAME);
                FileOutputStream fos = new FileOutputStream(out);
                byte[] buf = new byte[8192];
                int n;
                while ((n = is.read(buf)) > 0) fos.write(buf, 0, n);
                fos.close();
                is.close();
            }

            System.load(out.getAbsolutePath());
            XposedBridge.log("Zangetsu: loaded " + out.getAbsolutePath());

        } catch (Throwable t) {
            XposedBridge.log("Zangetsu: load error " + t);
        }
    }
}
