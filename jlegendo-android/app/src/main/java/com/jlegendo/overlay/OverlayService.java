package com.jlegendo.overlay;

import android.app.Notification;
import android.app.NotificationChannel;
import android.app.NotificationManager;
import android.app.Service;
import android.content.Context;
import android.content.Intent;
import android.graphics.Color;
import android.graphics.PixelFormat;
import android.os.Build;
import android.os.IBinder;
import android.view.Gravity;
import android.view.MotionEvent;
import android.view.View;
import android.view.WindowManager;
import android.widget.FrameLayout;
import android.widget.ImageView;
import android.widget.TextView;

public class OverlayService extends Service {
    private static final String CHANNEL = "jlegendo_overlay";
    private WindowManager wm;
    private View bubble;
    private View panel;
    private WindowManager.LayoutParams bubbleParams;
    private WindowManager.LayoutParams panelParams;

    @Override public void onCreate() {
        super.onCreate();
        createNotification();
        startForeground(7, buildNotification());
        wm = (WindowManager)getSystemService(WINDOW_SERVICE);
        showBubble();
    }

    private void createNotification() {
        if (Build.VERSION.SDK_INT >= 26) {
            NotificationChannel c = new NotificationChannel(CHANNEL, "Floating menu", NotificationManager.IMPORTANCE_LOW);
            ((NotificationManager)getSystemService(NOTIFICATION_SERVICE)).createNotificationChannel(c);
        }
    }
    private Notification buildNotification() {
        Notification.Builder b = Build.VERSION.SDK_INT >= 26
                ? new Notification.Builder(this, CHANNEL) : new Notification.Builder(this);
        return b.setSmallIcon(android.R.drawable.ic_dialog_info)
                .setContentTitle("@jlegendo")
                .setContentText("Slankiojantis meniu veikia")
                .build();
    }
    private int overlayType() {
        return Build.VERSION.SDK_INT >= 26 ? WindowManager.LayoutParams.TYPE_APPLICATION_OVERLAY
                : WindowManager.LayoutParams.TYPE_PHONE;
    }
    private int dp(float v) { return (int)(v * getResources().getDisplayMetrics().density + 0.5f); }

    private void showBubble() {
        TextView b = new TextView(this);
        b.setText("J"); b.setTextColor(Color.WHITE); b.setTextSize(19); b.setGravity(Gravity.CENTER);
        b.setBackground(makeCircle()); b.setElevation(dp(8));
        bubble = b;
        bubbleParams = new WindowManager.LayoutParams(dp(54), dp(54), overlayType(),
                WindowManager.LayoutParams.FLAG_NOT_FOCUSABLE | WindowManager.LayoutParams.FLAG_LAYOUT_IN_SCREEN,
                PixelFormat.TRANSLUCENT);
        bubbleParams.gravity = Gravity.TOP | Gravity.START;
        bubbleParams.x = dp(18); bubbleParams.y = dp(180);
        attachDrag(bubble, bubbleParams, true);
        wm.addView(bubble, bubbleParams);
    }

    private android.graphics.drawable.GradientDrawable makeCircle() {
        android.graphics.drawable.GradientDrawable d = new android.graphics.drawable.GradientDrawable();
        d.setShape(android.graphics.drawable.GradientDrawable.OVAL);
        d.setColor(Color.rgb(230, 153, 77));
        d.setStroke(dp(2), Color.rgb(210, 190, 180));
        return d;
    }

    private void showPanel() {
        if (panel != null) return;
        FrameLayout root = new FrameLayout(this);
        root.setBackgroundColor(Color.TRANSPARENT);
        ImageView image = new ImageView(this);
        try { image.setImageDrawable(android.graphics.drawable.Drawable.createFromStream(getAssets().open("menu_preview.png"), null)); }
        catch (Exception ignored) { }
        image.setScaleType(ImageView.ScaleType.FIT_CENTER);
        root.addView(image, new FrameLayout.LayoutParams(-1, -1));

        // The transparent top-left strip is a drag handle; menu artwork itself is kept intact.
        View drag = new View(this);
        drag.setBackgroundColor(Color.TRANSPARENT);
        FrameLayout.LayoutParams dp = new FrameLayout.LayoutParams(dp(110), dp(42), Gravity.TOP | Gravity.LEFT);
        root.addView(drag, dp);
        TextView close = new TextView(this);
        close.setText("×"); close.setTextSize(22); close.setTextColor(Color.WHITE);
        close.setGravity(Gravity.CENTER); close.setBackground(makeCircle());
        FrameLayout.LayoutParams cp = new FrameLayout.LayoutParams(dp(34), dp(34), Gravity.TOP | Gravity.RIGHT);
        cp.setMargins(0, dp(4), dp(4), 0); root.addView(close, cp);
        close.setOnClickListener(v -> hidePanel());

        panel = root;
        panelParams = new WindowManager.LayoutParams(dp(350), dp(212), overlayType(),
                WindowManager.LayoutParams.FLAG_NOT_FOCUSABLE | WindowManager.LayoutParams.FLAG_LAYOUT_IN_SCREEN,
                PixelFormat.TRANSLUCENT);
        panelParams.gravity = Gravity.TOP | Gravity.START;
        panelParams.x = dp(12); panelParams.y = dp(150);
        attachDrag(drag, panelParams, false);
        wm.addView(panel, panelParams);
    }

    private void hidePanel() {
        if (panel != null) { try { wm.removeView(panel); } catch (Exception ignored) {} panel = null; }
    }

    private void attachDrag(View target, WindowManager.LayoutParams params, boolean toggleOnTap) {
        target.setOnTouchListener(new View.OnTouchListener() {
            float downX, downY; int startX, startY; boolean moved;
            @Override public boolean onTouch(View v, MotionEvent e) {
                switch (e.getAction()) {
                    case MotionEvent.ACTION_DOWN:
                        downX = e.getRawX(); downY = e.getRawY(); startX = params.x; startY = params.y; moved = false; return true;
                    case MotionEvent.ACTION_MOVE:
                        float dx = e.getRawX() - downX, dy = e.getRawY() - downY;
                        if (Math.abs(dx) > dp(4) || Math.abs(dy) > dp(4)) moved = true;
                        if (moved) { params.x = startX + (int)dx; params.y = startY + (int)dy; try { wm.updateViewLayout(toggleOnTap ? bubble : panel, params); } catch (Exception ignored) {} }
                        return true;
                    case MotionEvent.ACTION_UP:
                        if (toggleOnTap && !moved) { if (panel == null) showPanel(); else hidePanel(); }
                        return true;
                }
                return true;
            }
        });
    }

    @Override public int onStartCommand(Intent intent, int flags, int startId) { return START_STICKY; }
    @Override public void onDestroy() {
        hidePanel();
        if (bubble != null) { try { wm.removeView(bubble); } catch (Exception ignored) {} bubble = null; }
        super.onDestroy();
    }
    @Override public IBinder onBind(Intent intent) { return null; }
}
