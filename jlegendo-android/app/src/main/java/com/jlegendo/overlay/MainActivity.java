package com.jlegendo.overlay;

import android.app.Activity;
import android.content.Intent;
import android.content.pm.PackageManager;
import android.net.Uri;
import android.os.Build;
import android.os.Bundle;
import android.provider.Settings;
import android.graphics.Color;
import android.view.Gravity;
import android.view.View;
import android.view.WindowManager;
import android.widget.Button;
import android.widget.EditText;
import android.widget.LinearLayout;
import android.widget.TextView;

public class MainActivity extends Activity {
    // Demo-only local check. A key embedded in an APK can be extracted.
    private static final String DEMO_KEY = "@tg.jlegendo";
    private EditText keyInput;
    private TextView status;
    private boolean waitingForOverlayPermission = false;
    private static final int REQ_NOTIFICATIONS = 41;

    @Override public void onCreate(Bundle state) {
        super.onCreate(state);
        getWindow().setStatusBarColor(Color.rgb(38, 26, 26));
        getWindow().setNavigationBarColor(Color.rgb(38, 26, 26));

        LinearLayout root = new LinearLayout(this);
        root.setOrientation(LinearLayout.VERTICAL);
        root.setGravity(Gravity.CENTER_HORIZONTAL);
        root.setPadding(dp(28), dp(44), dp(28), dp(28));
        root.setBackgroundColor(Color.rgb(247, 242, 239));

        TextView title = new TextView(this);
        title.setText("@jlegendo");
        title.setTextColor(Color.rgb(38, 26, 26));
        title.setTextSize(28);
        title.setGravity(Gravity.CENTER);
        root.addView(title, matchWrap());

        TextView hint = new TextView(this);
        hint.setText("Leidimas rodyti virš kitų programų reikalingas slankiojančiam meniu.");
        hint.setTextColor(Color.DKGRAY);
        hint.setTextSize(14);
        hint.setGravity(Gravity.CENTER);
        LinearLayout.LayoutParams hp = matchWrap(); hp.topMargin = dp(18);
        root.addView(hint, hp);

        keyInput = new EditText(this);
        keyInput.setSingleLine(true);
        keyInput.setHint("Enter key");
        keyInput.setTextSize(16);
        LinearLayout.LayoutParams kp = matchWrap(); kp.topMargin = dp(28);
        root.addView(keyInput, kp);

        Button start = new Button(this);
        start.setText("START");
        LinearLayout.LayoutParams bp = matchWrap(); bp.topMargin = dp(18);
        root.addView(start, bp);
        start.setOnClickListener(v -> begin());

        status = new TextView(this);
        status.setTextColor(Color.rgb(130, 65, 40));
        status.setTextSize(13);
        LinearLayout.LayoutParams sp = matchWrap(); sp.topMargin = dp(14);
        root.addView(status, sp);

        setContentView(root);
    }

    private void begin() {
        if (!DEMO_KEY.equals(keyInput.getText().toString().trim())) {
            status.setText("Neteisingas KEY.");
            return;
        }
        if (Build.VERSION.SDK_INT >= 23 && !Settings.canDrawOverlays(this)) {
            waitingForOverlayPermission = true;
            status.setText("Suteik leidimą ir grįžk į programėlę.");
            Intent i = new Intent(Settings.ACTION_MANAGE_OVERLAY_PERMISSION,
                    Uri.parse("package:" + getPackageName()));
            startActivity(i);
            return;
        }
        continueAfterPermissions();
    }

    private void continueAfterPermissions() {
        if (Build.VERSION.SDK_INT >= 33 &&
                checkSelfPermission("android.permission.POST_NOTIFICATIONS") != PackageManager.PERMISSION_GRANTED) {
            requestPermissions(new String[]{"android.permission.POST_NOTIFICATIONS"}, REQ_NOTIFICATIONS);
            return;
        }
        startOverlay();
    }

    @Override public void onRequestPermissionsResult(int requestCode, String[] permissions, int[] grantResults) {
        super.onRequestPermissionsResult(requestCode, permissions, grantResults);
        if (requestCode == REQ_NOTIFICATIONS) startOverlay();
    }

    @Override protected void onResume() {
        super.onResume();
        if (waitingForOverlayPermission && Build.VERSION.SDK_INT >= 23 && Settings.canDrawOverlays(this)) {
            waitingForOverlayPermission = false;
            continueAfterPermissions();
        }
    }

    private void startOverlay() {
        Intent i = new Intent(this, OverlayService.class);
        if (Build.VERSION.SDK_INT >= 26) startForegroundService(i); else startService(i);
        status.setText("Slankiojantis meniu paleistas. Grįžk į kitą programą.");
    }

    private int dp(float v) { return (int)(v * getResources().getDisplayMetrics().density + 0.5f); }
    private LinearLayout.LayoutParams matchWrap() {
        return new LinearLayout.LayoutParams(WindowManager.LayoutParams.MATCH_PARENT,
                WindowManager.LayoutParams.WRAP_CONTENT);
    }
}
